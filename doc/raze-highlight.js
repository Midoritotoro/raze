(function () {
    'use strict';

    function escapeHtml(text) {
        return text
            .replace(/&/g, '&amp;')
            .replace(/</g, '&lt;')
            .replace(/>/g, '&gt;');
    }

    var KNOWN_NS = {
        std: 1, ranges: 1, views: 1, chrono: 1, filesystem: 1, execution: 1,
        raze: 1, vx: 1, math: 1, algorithm: 1, options: 1, meta: 1,
        arch: 1, literals: 1, expr_ops: 1, concepts: 1, detail: 1,
        placeholders: 1
    };

    var KNOWN_TYPES = {
        array: 1, vector: 1, string: 1, string_view: 1, span: 1, tuple: 1, pair: 1,
        optional: 1, variant: 1, unique_ptr: 1, shared_ptr: 1, initializer_list: 1,
        identity: 1, equal_to: 1, not_equal_to: 1, less: 1, greater: 1,
        less_equal: 1, greater_equal: 1, plus: 1, minus: 1, multiplies: 1,
        ostream: 1, istream: 1, size_t: 1, ptrdiff_t: 1,
        int8_t: 1, int16_t: 1, int32_t: 1, int64_t: 1,
        uint8_t: 1, uint16_t: 1, uint32_t: 1, uint64_t: 1,
        uintptr_t: 1, intptr_t: 1, nullptr_t: 1, index_sequence: 1,
        integral_constant: 1, common_type_t: 1, remove_cvref_t: 1, decay_t: 1,
        conditional_t: 1, is_same_v: 1, projected: 1, borrowed_iterator_t: 1,
        i8: 1, i16: 1, i32: 1, i64: 1, u8: 1, u16: 1, u32: 1, u64: 1, f32: 1, f64: 1,
        sizetype: 1, uintptr: 1, intptr: 1, diff_type: 1,
        simd: 1, simd_mask: 1, dsimd: 1, dmask: 1,
        fixed_abi: 1, native_abi: 1, runtime_abi: 1,
        index_t: 1, type_t: 1, ast_pack: 1, placeholder: 1, expr: 1,
        ProcessorFeatures: 1, ISA: 1, strategy: 1, strategy_mode: 1,
        mt_ptr_range: 1, mt_ptr_dest: 1, traits_t: 1, settings: 1,
        alignment_pack: 1, shuffle_pattern: 1, counter: 1
    };

    var KNOWN_CONCEPTS = {
        forward_iterator: 1, input_iterator: 1, bidirectional_iterator: 1,
        random_access_iterator: 1, contiguous_iterator: 1, output_iterator: 1,
        sentinel_for: 1, forward_range: 1, input_range: 1, bidirectional_range: 1,
        random_access_range: 1, contiguous_range: 1,
        indirect_unary_predicate: 1, indirect_binary_predicate: 1,
        simd_type: 1, simd_mask_type: 1, vla_simd_type: 1, vla_mask_type: 1,
        arithmetic_type: 1, scalar_arithmetic_type: 1, tuple_like: 1,
        integral: 1, floating_point: 1, unsigned_integral: 1, signed_integral: 1,
        same_as: 1, invocable: 1, convertible_to: 1, default_initializable: 1
    };

    var KNOWN_OPTIONS = {
        fstatic: 1, fscalar: 1, fautovec: 1, unseq: 1, par: 1,
        strict_types: 1, unaligned: 1, aligned: 1, unroll: 1,
        grain_size: 1, threads: 1, raw: 1, safe: 1, unsafe: 1,
        not_null: 1, uniform: 1, saturated: 1, ignore_unsupported: 1,
        shuffle_zero: 1
    };

    function isNamespaceName(name) {
        return Boolean(KNOWN_NS[name] || /^N_[A-Z0-9_]+$/.test(name));
    }

    function isTypeName(name, localTypes) {
        return Boolean(
            (localTypes && localTypes[name]) ||
            KNOWN_TYPES[name] ||
            /_(?:t|abi|tag|type|mode)$/.test(name) ||
            (/^[A-Z][A-Za-z0-9_]*$/.test(name) && !/^[A-Z][A-Z0-9_]{2,}$/.test(name))
        );
    }

    function collectLocalCppTypes(fragmentText) {
        var locals = Object.create(null);
        var m;
        var reUsing = /\busing\s+([A-Za-z_][A-Za-z0-9_]*)\s*=/g;
        while ((m = reUsing.exec(fragmentText)) !== null) {
            locals[m[1]] = 1;
        }
        var reDecl = /\b(?:struct|class|enum(?:\s+class)?|typename)\s+([A-Za-z_][A-Za-z0-9_]*)/g;
        while ((m = reDecl.exec(fragmentText)) !== null) {
            locals[m[1]] = 1;
        }
        return locals;
    }

    function fixIdEntityAndMergeText(line) {
        var child = line.firstChild;
        while (child) {
            var next = child.nextSibling;
            if (child.nodeType === 1 &&
                child.className === 'keywordtype' &&
                child.textContent === 'id' &&
                next &&
                next.nodeType === 3 &&
                /^[A-Za-z0-9_]/.test(next.nodeValue || '')) {
                next.nodeValue = 'id' + next.nodeValue;
                line.removeChild(child);
            }
            child = next;
        }
        // Merge adjacent text nodes so std::identity stays intact
        child = line.firstChild;
        while (child) {
            var n = child.nextSibling;
            if (child.nodeType === 3 && n && n.nodeType === 3) {
                child.nodeValue = (child.nodeValue || '') + (n.nodeValue || '');
                line.removeChild(n);
                continue;
            }
            child = n;
        }
    }

    function classifyQualifiedAnchor(anchorEl, localTypes) {
        var txt = anchorEl.textContent || '';
        if (!txt) {
            return;
        }
        var cls = anchorEl.className || '';
        var parts = txt.split('::');
        var lastCls = 'cpp-fn';
        var last = parts[parts.length - 1];

        if (/\bhl_(?:class|struct|union|typedef|enumeration)\b/.test(cls)) {
            lastCls = 'cpp-type';
        } else if (/\bhl_concept\b/.test(cls)) {
            lastCls = 'cpp-concept';
        } else if (/\bhl_namespace\b/.test(cls)) {
            lastCls = 'cpp-ns';
        } else if (/\bhl_(?:define|enumvalue)\b/.test(cls)) {
            lastCls = 'cpp-macro';
        } else if (/\bhl_function\b/.test(cls)) {
            lastCls = 'cpp-fn';
        } else if (KNOWN_OPTIONS[last]) {
            lastCls = 'cpp-macro';
        } else if (isTypeName(last, localTypes)) {
            lastCls = 'cpp-type';
        } else {
            lastCls = 'cpp-fn';
        }

        var html = '';
        for (var i = 0; i < parts.length; i++) {
            var seg = parts[i];
            if (i > 0) {
                html += '<span class="cpp-punct">::</span>';
            }
            if (i < parts.length - 1) {
                var prefixCls = isNamespaceName(seg) ? 'cpp-ns' : (isTypeName(seg, localTypes) ? 'cpp-type' : 'cpp-ns');
                html += '<span class="' + prefixCls + '">' + escapeHtml(seg) + '</span>';
            } else {
                html += '<span class="' + lastCls + '">' + escapeHtml(seg) + '</span>';
            }
        }
        anchorEl.innerHTML = html;
    }

    var CPP_TOKEN_RE = /(::|[A-Za-z_][A-Za-z0-9_]*|(?:0[xX][0-9a-fA-F']+|0[bB][01']+|\d[\d']*(?:\.\d[\d']*)?(?:[eE][+-]?\d+)?)[fFlLuUzZ]*|[{}()[\];,.])/g;

    function isTemplateCallAfter(after) {
        if (!after || after.charAt(0) !== '<') {
            return false;
        }
        var depth = 0;
        for (var i = 0; i < after.length; i++) {
            var ch = after.charAt(i);
            if (ch === ';' || ch === '{' || ch === '}') {
                return false;
            }
            if (ch === '<') {
                depth++;
            } else if (ch === '>') {
                depth--;
                if (depth === 0) {
                    var rest = after.slice(i + 1);
                    return /^\s*(?:\(|\[|\{)/.test(rest);
                }
            }
        }
        return false;
    }

    function tokenizeCppPlainText(txt, tailAfterNode, localTypes) {
        CPP_TOKEN_RE.lastIndex = 0;
        var out = '';
        var last = 0;
        var m;
        while ((m = CPP_TOKEN_RE.exec(txt)) !== null) {
            if (m.index > last) {
                out += escapeHtml(txt.slice(last, m.index));
            }
            var tok = m[0];
            var after = txt.slice(m.index + tok.length) + tailAfterNode;
            var cls = null;

            if (tok === '::' || /^[{}()[\];,.]$/.test(tok)) {
                cls = 'cpp-punct';
            } else if (/^\d/.test(tok)) {
                cls = 'raze-cpp-num';
            } else {
                if (/^\s*::/.test(after)) {
                    if (isNamespaceName(tok)) {
                        cls = 'cpp-ns';
                    } else if (isTypeName(tok, localTypes)) {
                        cls = 'cpp-type';
                    } else {
                        cls = 'cpp-ns';
                    }
                } else if (KNOWN_CONCEPTS[tok]) {
                    cls = 'cpp-concept';
                } else if (/^[A-Z][A-Z0-9_]{2,}$/.test(tok)) {
                    cls = 'cpp-macro';
                } else if (KNOWN_OPTIONS[tok]) {
                    cls = 'cpp-macro';
                } else if (isTypeName(tok, localTypes)) {
                    cls = 'cpp-type';
                } else if (/^\s*\(/.test(after) ||
                           isTemplateCallAfter(after) ||
                           /^\[[^\[\];{}]*\]\s*\(/.test(after)) {
                    cls = 'cpp-fn';
                } else if (/^<(?![<=\s])/.test(after)) {
                    cls = 'cpp-type';
                }
            }

            if (cls) {
                out += '<span class="' + cls + '">' + escapeHtml(tok) + '</span>';
            } else {
                out += escapeHtml(tok);
            }
            last = m.index + tok.length;
        }
        if (last < txt.length) {
            out += escapeHtml(txt.slice(last));
        }
        return out;
    }

    function enhanceCppFragment(fragment) {
        var localTypes = collectLocalCppTypes(fragment.textContent || '');
        var lines = fragment.querySelectorAll('div.line');
        for (var i = 0; i < lines.length; i++) {
            var line = lines[i];
            fixIdEntityAndMergeText(line);

            var child = line.firstChild;
            while (child) {
                var next = child.nextSibling;
                if (child.nodeType === 1 && child.tagName === 'A' && child.classList.contains('code')) {
                    classifyQualifiedAnchor(child, localTypes);
                } else if (child.nodeType === 3 && child.nodeValue && child.nodeValue.trim().length > 0) {
                    var tail = '';
                    var peek = next;
                    while (peek && tail.length < 48) {
                        tail += peek.textContent || '';
                        peek = peek.nextSibling;
                    }
                    var html = tokenizeCppPlainText(child.nodeValue, tail, localTypes);
                    if (html !== escapeHtml(child.nodeValue)) {
                        var holder = document.createElement('span');
                        holder.innerHTML = html;
                        var frag = document.createDocumentFragment();
                        while (holder.firstChild) {
                            frag.appendChild(holder.firstChild);
                        }
                        line.replaceChild(frag, child);
                    }
                }
                child = next;
            }
        }
    }

    function splitAsmComment(line) {
        var inQuote = false;
        for (var i = 0; i < line.length; i++) {
            var ch = line[i];
            if (ch === '"') {
                inQuote = !inQuote;
                continue;
            }
            if (inQuote) {
                continue;
            }
            if (ch === ';') {
                return [line.slice(0, i), line.slice(i)];
            }
            if (ch === '/' && i + 1 < line.length && line[i + 1] === '/') {
                return [line.slice(0, i), line.slice(i)];
            }
            if (ch === '#') {
                var prevWs = (i === 0 || /\s/.test(line[i - 1]));
                var nextChar = i + 1 < line.length ? line[i + 1] : '';
                if (prevWs && !/[0-9+-]/.test(nextChar)) {
                    return [line.slice(0, i), line.slice(i)];
                }
            }
        }
        return [line, ''];
    }

    function detectAsmArch(lines) {
        var nonEmpty = [];
        for (var i = 0; i < lines.length; i++) {
            if (lines[i].trim().length > 0) {
                nonEmpty.push(lines[i]);
            }
        }
        if (nonEmpty.length < 2) {
            return null;
        }

        var firstTrim = nonEmpty[0].trim();
        if (/^(?:\$\s|git\s|cmake\s|ctest\s|python3?\s|pip\s|sudo\s|apt|pkg\s|curl\s|Possible output:|FetchContent_|target_link_libraries|find_package|\[(?:PASS|FAIL|WARN|SKIP)\]|(?:unmasked|maskz|merged|input|output|result|expected)\s*:)/i.test(firstTrim)) {
            return null;
        }

        var scores = {
            x86: 0,
            arm64: 0,
            sve: 0,
            neon: 0,
            riscv: 0,
            rvv: 0,
            ppc: 0,
            wasm: 0
        };
        var opHits = {
            x86: 0,
            arm64: 0,
            riscv: 0,
            ppc: 0,
            wasm: 0
        };

        for (var j = 0; j < nonEmpty.length; j++) {
            var code = splitAsmComment(nonEmpty[j])[0];
            var trim = code.trim();
            if (!trim) {
                continue;
            }

            if (/%(?:zmm|ymm|xmm)\d+\b|\b(?:zmm|ymm|xmm)\d+\b|\bk[0-7]\b|\b(?:zmm|ymm|xmm|t|o|q|d|x)?(?:word|byte)\s+ptr\b|\{(?:z|sae|r[nduz]-sae|1to(?:2|4|8|16|32))\}/i.test(code)) {
                scores.x86 += 3;
                opHits.x86++;
            }
            if (/\b(?:endbr(?:32|64)|vpcmpeq\w*|vmov\w*|vfmadd\w*|vfmsub\w*|vfnmadd\w*|vfnmsub\w*|vpadd\w*|vpsub\w*|vptest\w*|vpmaskmov\w*|vperm\w*|vbroadcast\w*|movdq[au]|mov[au]ps|mov[au]pd|mov[lh]ps|movmsk(?:ps|pd)|pmovmskb|pcmpeq\w*|pcmpgt\w*|padd\w*|psub\w*|pshuf\w*|punpck\w*|pblend\w*|pinsr\w*|pextr\w*|addps|subps|mulps|divps|addpd|subpd|mulpd|divpd|pxor|pandn?|por|kortest\w*|kmov\w*|kand\w*|kor\w*|tzcnt|lzcnt|popcnt|bzhi|bextr|pdep|pext|cmov[a-z]{1,4}|xchg|PROC|ENDP)\b/.test(code)) {
                scores.x86 += 3;
                opHits.x86++;
            }
            if (/\b(?:r(?:ax|bx|cx|dx|si|di|bp|sp|ip|8|9|1[0-5])[dwb]?|e(?:ax|bx|cx|dx|si|di|bp|sp))\b/.test(code)) {
                scores.x86 += 2;
            }

            if (/\bz(?:3[01]|[12]?[0-9])\.[bhsdq]\b|\bp(?:1[0-5]|[0-9])(?:\.[bhsdq]|\/[zm])\b|\b(?:while(?:lo|ls|lt|le|hi|hs|gt|ge|rw|wr)|ptrue[s]?|pfalse|pfirst|pnext|ptest|cnt[bhdw]|cntp|inc[bhdw]|dec[bhdw]|rdvl|addvl|addpl|ld1[bhdw]|st1[bhdw]|fmad|movprfx|compact|splice|last[ab]|clast[ab]|brk[a-z]*|sunpk(?:hi|lo)|uunpk(?:hi|lo)|cmp(?:eq|ne|gt|ge|lt|le|hs|hi|lo|ls)|match|nmatch|histcnt|histseg)\b/.test(code)) {
                scores.arm64 += 4;
                scores.sve += 3;
                opHits.arm64++;
            }
            if (/\bv(?:3[01]|[12]?[0-9])\.(?:16b|8b|8h|4h|4s|2s|2d|1d|1q)(?:\[\d+\])?\b|\b(?:cmeq|cmgt|cmge|cmhi|cmhs|cmlt|cmle|fmla|fmls|dup|ext|tbl|tbx|zip[12]|uzp[12]|trn[12]|rev(?:16|32|64)|addv|smaxv|sminv|umaxv|uminv|uaddlv|saddlp|uaddlp|bsl|bit|bif|shrn2?|xtn2?|sdot|udot|scvtf|ucvtf)\b|\b(?:ldr|str)\s+[qd](?:3[01]|[12]?[0-9])\b/.test(code)) {
                scores.arm64 += 3;
                scores.neon += 2;
                opHits.arm64++;
            }
            if (/\b(?:adrp|blr|stp|ldp|cbn?z|tbn?z|lsr|lsl|csel|csinc|cset)\b|\bb\.(?:any|none|hi|lo|hs|ls|ne|eq|lt|gt|ge|le|cs|cc|mi|pl|vs|vc|al)\b|:(?:lo12|hi12|got|tls):/.test(code)) {
                scores.arm64 += 2;
                opHits.arm64++;
            } else if (/\b[xw](?:[0-9]|[12][0-9]|30|zr)\b/.test(code)) {
                scores.arm64 += 2;
            }

            if (/\b(?:vsetvli|vsetivli|vsetvl)\b|\b(?:vle|vse|vlse|vsse|vluxei|vloxei|vsuxei|vsoxei|vl\dre|vs\dr)(?:8|16|32|64)\.v\b|\b(?:vfmadd|vfnmadd|vfmsub|vfnmsub|vfmacc|vfnmacc|vfmsac|vfnmsac|vfadd|vfsub|vfmul|vfdiv|vfmin|vfmax|vadd|vsub|vmul|vmseq|vmsne|vmslt|vmsle|vmsgt|vmfeq|vmflt|vmfle|vmfgt|vfirst|vcpop|viota|vred[a-z]+|vfred[a-z]+|vmerge|vmv\d*r?|vfmv|vslide\w*|vrgather\w*|vcompress|vid)\.[a-z0-9.]+\b|\bv0\.t\b/.test(code)) {
                scores.riscv += 4;
                scores.rvv += 3;
                opHits.riscv++;
            }
            if (/\b(?:auipc|jalr|beqz|bnez|bltu|bgtu|bgeu|bgez|bltz|bgtz|blez|slli|srli|srai|addi|sh[123]add|add\.uw|slli\.uw|bleu|bgt|clz[w]?|ctz[w]?|cpop[w]?|orc\.b|rev8)\b|%pcrel_(?:hi|lo)|\be(?:8|16|32|64),\s*m(?:f?[1248])\b/.test(code)) {
                scores.riscv += 2;
                opHits.riscv++;
            } else if (/\b[ast][0-7]\b|\ba(?:1[01]|[0-7])\b/.test(code)) {
                scores.riscv += 1;
            }

            if (/\b(?:lxv\w*|stxv\w*|lvx\w*|stvx\w*|lve[bhw]x|stve[bhw]x|lvsl|lvsr|xxsel|xxland\w*|xxlor\w*|xxlxor|xxlnor|xxleqv|xxlnand|xxpermdi|xxsldwi|xxsplt\w*|xxmrghw|xxmrglw|xv[a-z0-9]+|xs[a-z0-9]+|vcmpeq\w*|vcmpgt\w*|vcmpne\w*|vsplt\w*|vperm\w*|vsel|vmrg\w*|vadd\w*|vsub\w*|vmul\w*|mtvsr\w*|mfvsr\w*|mtctr|mflr|mtlr|bdnz[+-]?|beqlr|bnelr|bctrl|cmpldi|cmpld|cmpdi|rldicr|srdi|stwu|subf|addis)\b|\b(?:vs\d+|vr\d+|cr[0-7])\b|@(?:toc@ha|toc@l|ha|l)\b/.test(code)) {
                scores.ppc += 3;
                opHits.ppc++;
            }

            if (/\b(?:v128\.(?:load\w*|store\w*|const|not|and|andnot|or|xor|bitselect|any_true)|(?:i8x16|i16x8|i32x4|i64x2|f32x4|f64x2)\.[a-z0-9_]+|local\.(?:get|set|tee)|global\.(?:get|set)|(?:i32|i64|f32|f64)\.(?:load\w*|store\w*|const|add|sub|mul)|br_if|br_table)\b/.test(code)) {
                scores.wasm += 4;
                opHits.wasm++;
            }
        }

        var armLabel = 'ARM64';
        if (scores.sve > 0) {
            armLabel = 'ARM64 SVE';
        } else if (scores.neon > 0) {
            armLabel = 'ARM64 NEON';
        }

        var candidates = [
            { key: 'x86', score: opHits.x86 > 0 ? scores.x86 : 0, label: 'x86-64' },
            { key: 'arm64', score: opHits.arm64 > 0 ? scores.arm64 : 0, label: armLabel },
            { key: 'riscv', score: opHits.riscv > 0 ? scores.riscv : 0, label: scores.rvv > 0 ? 'RISC-V RVV' : 'RISC-V' },
            { key: 'ppc', score: opHits.ppc > 0 ? scores.ppc : 0, label: 'PowerPC' },
            { key: 'wasm', score: opHits.wasm > 0 ? scores.wasm : 0, label: 'Wasm' }
        ];

        candidates.sort(function (a, b) {
            return b.score - a.score;
        });

        return candidates[0].score >= 3 ? candidates[0] : null;
    }

    var X86_PREFIX_RE = /^(?:rep|repe|repz|repne|repnz|lock|data16|addr32|bnd|notrack|xacquire|xrelease)$/i;

    var FLOW_OPS_BY_ARCH = {
        x86: /^(?:jmp|j[a-z]{1,4}|loop(?:e|z|ne|nz)?|callq?|retq?|retn|iretq?|leave|enter|syscall|sysret|int3?|ud2|endbr(?:32|64)|cmov(?:e|ne|z|nz|g|ge|l|le|a|ae|b|be|c|nc|o|no|s|ns|p|pe|po|np|na|nae|nb|nbe|ng|nge|nl|nle)|set(?:e|ne|z|nz|g|ge|l|le|a|ae|b|be|c|nc|o|no|s|ns|p|pe|po|np|na|nae|nb|nbe|ng|nge|nl|nle))$/i,
        arm64: /^(?:b|bl|blr|br|blraa|blrab|braa|brab|ret|retaa|retab|eret|b\.[a-z]+|b(?:eq|ne|cs|hs|cc|lo|mi|pl|vs|vc|hi|ls|ge|lt|gt|le|al|nv)|cbn?z|tbn?z|csel|csinc|csinv|csneg|csetm?|cinc|cinv|cneg|ccmp|ccmn|svc|hvc|smc|brk|hlt|bti|pac[a-z0-9]+|aut[a-z0-9]+)$/i,
        riscv: /^(?:j|jr|jal|jalr|ret|tail|call|beq|bne|blt|bge|bltu|bgeu|bgt|ble|bgtu|bleu|beqz|bnez|bltz|bgez|bgtz|blez|ecall|ebreak|[msu]ret|wfi|fence(?:\.i)?)$/i,
        ppc: /^(?:b|bl|ba|bla|bc|bcl|bclr|bclrl|bcctr|bcctrl|blr|bctr|bctrl|bdnz[+-]?|bdz[+-]?|b(?:eq|ne|lt|le|gt|ge|so|ns)(?:lr|ctr)?[+-]?|sc|trap|twi?|tdi?|isel|mtctr|mtlr|mflr|mfctr)$/i,
        wasm: /^(?:block|loop|end|if|else|br|br_if|br_table|call|call_indirect|return|return_call|return_call_indirect|unreachable|select|try|catch|throw)$/i
    };

    function isFlowMnemonic(op, archKey) {
        var re = FLOW_OPS_BY_ARCH[archKey];
        if (re) {
            return re.test(op);
        }
        return FLOW_OPS_BY_ARCH.x86.test(op) || FLOW_OPS_BY_ARCH.arm64.test(op);
    }

    var BIT_OPS_BY_ARCH = {
        x86: /^(?:bzhi|bextr|blsi|blsr|blsmsk|pdep|pext|andn|rorx|shlx|shrx|sarx|bswap|crc32|(?:tzcnt|lzcnt|popcnt|bsf|bsr|bt[src]?|and|or|xor|not|shl|shr|sar|sal|rol|ror|rcl|rcr|shld|shrd)[bwlq]?)$/i,
        arm64: /^(?:ands?|orr|eor|eon|bics?|orn|mvn|lslv?|lsrv?|asrv?|rorv?|ubf(?:x|m|iz)|sbf(?:x|m|iz)|bf(?:i|m|xil|c)|extr|clz|cls|rbit|rev(?:16|32|64)?|tst|crc32[a-z0-9]*)$/i,
        riscv: /^(?:andi?|ori?|xori?|not|sll(?:i|w|iw|i\.uw)?|srl(?:i|w|iw)?|sra(?:i|w|iw)?|andn|orn|xnor|clzw?|ctzw?|cpopw?|rolw?|ror(?:i|w|iw)?|rev8|orc\.b|b(?:clr|ext|inv|set)i?|sh[123]add(?:\.uw)?|clmul[hr]?)$/i,
        ppc: /^(?:and(?:c)?\.?|andi\.|andis\.|or(?:c)?\.?|ori|oris|xor\.?|xori|xoris|nand\.?|nor\.?|eqv\.?|rld(?:ic[lr]?|imi|cl|cr)\.?|rlw(?:inm|imi|nm)\.?|s[lr][wd]\.?|sra[wd]i?\.?|s[lr]di\.?|s[lr]wi\.?|clrl[wd]i\.?|cnt[lt]z[wd]\.?|popcnt[bwd]|bpermd|pdepd|pextd)$/i,
        wasm: /^(?:i32|i64)\.(?:and|or|xor|shl|shr_[su]|rot[lr]|clz|ctz|popcnt)$/i
    };

    function isBitMnemonic(op, archKey) {
        var re = BIT_OPS_BY_ARCH[archKey];
        if (re) {
            return re.test(op);
        }
        return false;
    }

    var ARM64_SHARED_SIMD_OPS_RE = /^(?:add|sub|subr|mul|mla|mls|mad|msb|and|ands|orr|orrs|eor|eors|bic|bics|orn|orns|nand|nands|nor|nors|mvn|not|nots|neg|abs|lsl|lsr|asr|shl|mov|ldr|str|ldp|stp|ldur|stur|sdiv|udiv|sdivr|udivr|smin|smax|umin|umax|clz|cls|rbit|adr)$/i;
    var ARM64_VEC_REG_TEST_RE = /(?:^|[^A-Za-z0-9_])(?:[zv](?:3[01]|[12]?[0-9])|p(?:1[0-5]|[0-9])(?:\.[bhsdq]|\/[zm])|[qdshb](?:3[01]|[12]?[0-9]))(?![A-Za-z0-9_])/i;
    var X86_VEC_REG_TEST_RE = /(?:^|[^A-Za-z0-9_])%?(?:[xyz]mm(?:3[01]|[12]?[0-9])|mm[0-7]|k[0-7])(?![A-Za-z0-9_])/i;

    function isSimdMnemonic(op, archKey, operands) {
        if (archKey === 'x86') {
            if (/^(?!ver[rw]$)v[a-z0-9]+$/i.test(op)) {
                return true;
            }
            if (/^k(?:add|and|andn|mov|not|or|ortest|shiftl|shiftr|test|unpck|xnor|xor)[bdqw]+$/i.test(op)) {
                return true;
            }
            if (/^(?:(?:add|sub|mul|div|sqrt|rsqrt|rcp|min|max|hadd|hsub|addsub|dp|round|cmp|u?comi|and|andn|or|xor|shuf|unpck[lh]|blendv?|mov(?:a|u|l|h|hl|lh|msk|nt|ddup|shdup|sldup)?)(?:ps|pd|ss|sd)|cvt[a-z0-9]*2[a-z0-9]+|insertps|extractps|ldmxcsr|stmxcsr|fxsave|fxrstor|emms|sfence|lfence|mfence|prefetch(?:t[0-2]|nta|w)|mov(?:d|q|dqa|dqu|ntdq|ntdqa|q2dq|dq2q)|lddqu|maskmov(?:dqu|q)|p(?:abs|add|alignr|and|andn|avg|blend|clmul|cmp|ext|extr|hadd|hsub|insr|madd|max|min|mov|mul|or|s[lr]a|s[lr]l|s[lr]r|sad|shuf|sign|sub|test|unpck|xor)[a-z0-9]*|mpsadbw|phminposuw|aes[a-z0-9]+|sha[a-z0-9]+|gf2p8[a-z0-9]+|pclmulqdq)$/i.test(op)) {
                return true;
            }
            if (/^mov$/i.test(op) && operands && X86_VEC_REG_TEST_RE.test(operands)) {
                return true;
            }
            return false;
        }
        if (archKey === 'arm64') {
            if (/^(?:while(?:lo|ls|lt|le|hi|hs|gt|ge|rw|wr)|ptrue[s]?|pfalse|pfirst|pnext|ptest|punpk(?:hi|lo)|cnt[bhdw]|cntp|inc[bhdw]|incp|dec[bhdw]|decp|sqinc[bhdw]|sqincp|uqinc[bhdw]|uqincp|sqdec[bhdw]|sqdecp|uqdec[bhdw]|uqdecp|rdvl|addvl|addpl|brk(?:a|as|b|bs|pa|pas|pb|pbs|n|ns)|movprfx|compact|splice|last[ab]|clast[ab]|sel|cterm(?:eq|ne)|ld[1-4][bhdwq]?r?|st[1-4][bhdwq]?|ldnt1[bhdw]?|stnt1[bhdw]?|ldff1[bhdw]?|ldnf1[bhdw]?|ld1r[bhdw]?|ld1r[qo][bhdw]|prf[bhwd]|f(?:add|adda|addp|addv|sub|subr|mul|mulx|div|divr|mad|mla|mls|msb|nmad|nmla|nmls|nmsb|madd|msub|nmadd|nmsub|max|maxp|maxv|maxnm|maxnmp|maxnmv|min|minp|minv|minnm|minnmp|minnmv|abs|abd|neg|sqrt|mov|cmp|cmpe|ccmp|ccmpe|csel|cmeq|cmge|cmgt|cmle|cmlt|cmne|cmpeq|cmpge|cmpgt|cmple|cmplt|cmpne|cmpo|cmpuo|cvt[a-z0-9]*|rint[a-z0-9]*|recpe|recps|recpx|rsqrte|rsqrts|scale|expa|trig[a-z]*|tmad|tsmul|tssel|cadd|cmla|logb)[a-z0-9]*|scvtf|ucvtf|dup|dupm|index|ins|insr|umov|smov|fmov|tbl|tbx|zip[12]?|uzp[12]?|trn[12]?|ext|rev[bhdw]?|rev(?:16|32|64)|sunpk(?:hi|lo)|uunpk(?:hi|lo)|cmp(?:eq|ne|gt|ge|lt|le|hs|hi|lo|ls)|cm(?:eq|gt|ge|hi|hs|lt|le|tst)|fac(?:ge|gt|le|lt)|bsl|bsl1n|bsl2n|nbsl|bit|bif|eor3|bcax|xar|rax1|cnt|cnot|addv|uaddv|saddv|addp|saddlp|uaddlp|sadalp|uadalp|saddl2?|uaddl2?|saddw2?|uaddw2?|ssubl2?|usubl2?|ssubw2?|usubw2?|addhn2?|raddhn2?|subhn2?|rsubhn2?|smax[pv]?|smin[pv]?|umax[pv]?|umin[pv]?|orv|andv|eorv|sq[a-z0-9]+|uq[a-z0-9]+|suqadd|usqadd|shadd|uhadd|srhadd|urhadd|shsub|uhsub|sabal?2?|uabal?2?|sabdl?2?|uabdl?2?|smul[a-z0-9]*|umul[a-z0-9]*|pmul[a-z0-9]*|smla[a-z0-9]*|umla[a-z0-9]*|smls[a-z0-9]*|umls[a-z0-9]*|sdot|udot|usdot|sudot|bfdot|bfmmla|bfmlal[bt]|bfcvt[a-z]*|smmla|ummla|usmmla|sshl|ushl|sshr|ushr|srshr|urshr|ssra|usra|srsra|ursra|sli|sri|shrn2?|rshrn2?|shll2?|sshll2?|ushll2?|xtn2?|sxtl2?|uxtl2?|match|nmatch|histcnt|histseg|aes[a-z0-9]+|sha[a-z0-9]+|sm3[a-z0-9]+|sm4[a-z0-9]+|bdep|bext|bgrp|adcl[bt]|sbcl[bt]|cadd|cmla|cdot|aba|abd)$/i.test(op)) {
                return true;
            }
            if (operands && ARM64_SHARED_SIMD_OPS_RE.test(op) && ARM64_VEC_REG_TEST_RE.test(operands)) {
                return true;
            }
            return false;
        }
        if (archKey === 'riscv') {
            if (/^v[a-z0-9_.]+$/i.test(op)) {
                return true;
            }
            return /^f(?:add|sub|mul|div|sqrt|madd|msub|nmadd|nmsub|min|max|sgnj[nx]?|eq|lt|le|cvt|mv|class|lw|ld|lq|lh|sw|sd|sq|sh)(?:\.[a-z0-9.]+)?$/i.test(op);
        }
        if (archKey === 'ppc') {
            if (/^(?:lxv[a-z0-9]*|stxv[a-z0-9]*|lvx[a-z0-9]*|stvx[a-z0-9]*|lve[bhw]x|stve[bhw]x|lvsl|lvsr|mtvsr[a-z0-9]*|mfvsr[a-z0-9]*|xx[a-z0-9]+|xv[a-z0-9]+|xs[a-z0-9]+|v[a-z0-9]+\.?)$/i.test(op)) {
                return true;
            }
            return /^(?:f(?:add|sub|mul|div|madd|msub|nmadd|nmsub|sqrt|rsqrte|re|sel|abs|nabs|neg|mr|cmp[ou]|ct[a-z]+|cf[a-z]+|rsp|ri[mnzp]|cpsgn)s?\.?|lf[sd]u?x?|stf[sd]u?x?)$/i.test(op);
        }
        if (archKey === 'wasm') {
            return /^(?:v128|i8x16|i16x8|i32x4|i64x2|f32x4|f64x2)\.[a-z0-9_]+$/i.test(op);
        }
        return false;
    }

    function classifyMnemonic(op, archKey, operands) {
        if (op.charAt(0) === '.') {
            return 'asm-meta';
        }
        if (isSimdMnemonic(op, archKey, operands)) {
            return 'asm-simd-op';
        }
        if (isFlowMnemonic(op, archKey)) {
            return 'asm-flow-op';
        }
        if (isBitMnemonic(op, archKey)) {
            return 'asm-bit-op';
        }
        return 'asm-op';
    }

    var ASM_BASE_TOKENS_PREFIX = '"[^"]*"|\\.[A-Za-z_][A-Za-z0-9_$.]*|\\$L[A-Za-z0-9_@$.]*';
    var ASM_BASE_TOKENS_SUFFIX = '#?-?(?:0[xX][0-9a-fA-F]+|\\b\\d+)|[\\[\\](),+:*\\-/{}<>=!]|\\b[A-Za-z_][A-Za-z0-9_]*\\b';

    var ARCH_OPERAND_SPECS = {
        x86: {
            metaRe: /^(?:\{(?:z|sae|r[nduz]-sae|1to(?:2|4|8|16|32))\}|(?:zmmword|ymmword|xmmword|tbyte|oword|qword|dword|word|byte|fword)\s+ptr|ptr|offset|flat|rel|short|near|far|PROC|ENDP)$/i,
            vecRe: /^%?(?:[xyz]mm(?:3[01]|[12]?[0-9])|mm[0-7]|k[0-7]|st\([0-7]\)|st[0-7]|tmm[0-7])$/i,
            regRe: /^%?(?:r(?:ax|bx|cx|dx|si|di|bp|sp|ip|flags|(?:8|9|1[0-5])[dwb]?)|e(?:ax|bx|cx|dx|si|di|bp|sp|ip|flags)|[abcd][hlx]|[sd]il?|[bs]pl?|[cdefgs]s)$/i,
            tokenRe: new RegExp(
                '(' + ASM_BASE_TOKENS_PREFIX +
                '|\\{(?:z|sae|r[nduz]-sae|1to(?:2|4|8|16|32))\\}' +
                '|\\b(?:zmmword|ymmword|xmmword|tbyte|oword|qword|dword|word|byte|fword)\\s+ptr\\b' +
                '|\\b(?:ptr|offset|flat|rel|short|near|far|PROC|ENDP)\\b' +
                '|%(?:[xyz]mm(?:3[01]|[12]?[0-9])|mm[0-7]|k[0-7]|st\\([0-7]\\)|st[0-7]|tmm[0-7]|r(?:ax|bx|cx|dx|si|di|bp|sp|ip|flags|(?:8|9|1[0-5])[dwb]?)|e(?:ax|bx|cx|dx|si|di|bp|sp|ip|flags)|[abcd][hlx]|[sd]il?|[bs]pl?|[cdefgs]s)\\b' +
                '|\\b(?:[xyz]mm(?:3[01]|[12]?[0-9])|mm[0-7]|k[0-7]|st\\([0-7]\\)|st[0-7]|tmm[0-7])\\b' +
                '|\\b(?:r(?:ax|bx|cx|dx|si|di|bp|sp|ip|flags|(?:8|9|1[0-5])[dwb]?)|e(?:ax|bx|cx|dx|si|di|bp|sp|ip|flags)|[abcd][hlx]|[sd]il?|[bs]pl?|[cdefgs]s)\\b' +
                '|' + ASM_BASE_TOKENS_SUFFIX + ')',
                'gi'
            )
        },
        arm64: {
            metaRe: /^(?::(?:lo12|hi12|got|got_lo12|tls|tprel_hi12|tprel_lo12|pg_hi21):|all|pow2|vl(?:1|2|3|4|5|6|7|8|16|32|64|128|256)|mul[34]|lsl|lsr|asr|ror|msl|uxtb|uxth|uxtw|uxtx|sxtb|sxth|sxtw|sxtx|eq|ne|cs|hs|cc|lo|mi|pl|vs|vc|hi|ls|ge|lt|gt|le|al|nv|sy|ish|ishst|ishld|nsh|osh|any|none|first|nfrst|last|nlast|pmore|plast|tcont|tstop)$/i,
            vecRe: /^(?:z(?:3[01]|[12]?[0-9])(?:\.[bhsdq])?|v(?:3[01]|[12]?[0-9])(?:\.(?:16b|8b|8h|4h|4s|2s|2d|1d|1q|[bhsdq])(?:\[\d+\])?)?|p(?:1[0-5]|[0-9])(?:\.[bhsdq]|\/[zm])?|[qdshb](?:3[01]|[12]?[0-9])|za(?:\.[bhsdq])?)$/i,
            regRe: /^(?:[xw](?:30|[12]?[0-9]|zr)|w?sp|lr|fp|nzcv|fpcr|fpsr)$/i,
            tokenRe: new RegExp(
                '(' + ASM_BASE_TOKENS_PREFIX +
                '|:(?:lo12|hi12|got|got_lo12|tls|tprel_hi12|tprel_lo12|pg_hi21):' +
                '|\\b(?:all|pow2|vl(?:1|2|3|4|5|6|7|8|16|32|64|128|256)|mul[34]|lsl|lsr|asr|ror|msl|uxtb|uxth|uxtw|uxtx|sxtb|sxth|sxtw|sxtx|eq|ne|cs|hs|cc|lo|mi|pl|vs|vc|hi|ls|ge|lt|gt|le|al|nv|sy|ish|ishst|ishld|nsh|osh|any|none|first|nfrst|last|nlast|pmore|plast|tcont|tstop)\\b' +
                '|\\b(?:z(?:3[01]|[12]?[0-9])(?:\\.[bhsdq])?|v(?:3[01]|[12]?[0-9])(?:\\.(?:16b|8b|8h|4h|4s|2s|2d|1d|1q|[bhsdq])(?:\\[\\d+\\])?)?|p(?:1[0-5]|[0-9])(?:\\.[bhsdq]|\\/[zm])?|[qdshb](?:3[01]|[12]?[0-9])|za(?:\\.[bhsdq])?)\\b' +
                '|\\b(?:[xw](?:30|[12]?[0-9]|zr)|w?sp|lr|fp|nzcv|fpcr|fpsr)\\b' +
                '|' + ASM_BASE_TOKENS_SUFFIX + ')',
                'gi'
            )
        },
        riscv: {
            metaRe: /^(?:%(?:pcrel_hi|pcrel_lo|hi|lo|tprel_hi|tprel_lo|tprel_add|got_pcrel_hi)|e(?:8|16|32|64)|m(?:f?[1248])|t[au]|m[au]|rne|rtz|rdn|rup|rmm|dyn|vlenb|vl|vtype|vxrm|vxsat|vstart|vcsr|fflags|frm|fcsr)$/i,
            vecRe: /^(?:v(?:3[01]|[12]?[0-9])(?:\.t)?|f(?:3[01]|[12]?[0-9])|fa[0-7]|ft(?:1[01]|[0-9])|fs(?:1[01]|[0-9]))$/i,
            regRe: /^(?:x(?:3[01]|[12]?[0-9])|zero|ra|sp|gp|tp|fp|t[0-6]|s(?:1[01]|[0-9])|a[0-7])$/i,
            tokenRe: new RegExp(
                '(' + ASM_BASE_TOKENS_PREFIX +
                '|%(?:pcrel_hi|pcrel_lo|hi|lo|tprel_hi|tprel_lo|tprel_add|got_pcrel_hi)' +
                '|\\b(?:e(?:8|16|32|64)|m(?:f?[1248])|t[au]|m[au]|rne|rtz|rdn|rup|rmm|dyn|vlenb|vl|vtype|vxrm|vxsat|vstart|vcsr|fflags|frm|fcsr)\\b' +
                '|\\b(?:v(?:3[01]|[12]?[0-9])(?:\\.t)?|f(?:3[01]|[12]?[0-9])|fa[0-7]|ft(?:1[01]|[0-9])|fs(?:1[01]|[0-9]))\\b' +
                '|\\b(?:x(?:3[01]|[12]?[0-9])|zero|ra|sp|gp|tp|fp|t[0-6]|s(?:1[01]|[0-9])|a[0-7])\\b' +
                '|' + ASM_BASE_TOKENS_SUFFIX + ')',
                'gi'
            )
        },
        ppc: {
            metaRe: /^@(?:toc@ha|toc@l|toc|ha|l|h|higher|highest|plt|got)$/i,
            vecRe: /^(?:vs(?:6[0-3]|[1-5]?[0-9])|vr(?:3[01]|[12]?[0-9])|v(?:3[01]|[12]?[0-9])|f(?:3[01]|[12]?[0-9]))$/i,
            regRe: /^(?:r(?:3[01]|[12]?[0-9])|cr[0-7]|lr|ctr|xer|vrsave)$/i,
            tokenRe: new RegExp(
                '(' + ASM_BASE_TOKENS_PREFIX +
                '|@(?:toc@ha|toc@l|toc|ha|l|h|higher|highest|plt|got)\\b' +
                '|\\b(?:vs(?:6[0-3]|[1-5]?[0-9])|vr(?:3[01]|[12]?[0-9])|v(?:3[01]|[12]?[0-9])|f(?:3[01]|[12]?[0-9]))\\b' +
                '|\\b(?:r(?:3[01]|[12]?[0-9])|cr[0-7]|lr|ctr|xer|vrsave)\\b' +
                '|' + ASM_BASE_TOKENS_SUFFIX + ')',
                'gi'
            )
        },
        wasm: {
            metaRe: /^(?:offset|align|mut|param|result|local|global|memory|table|type|func|export|import|i32|i64|f32|f64|v128)$/i,
            vecRe: null,
            regRe: /^\$[A-Za-z0-9_$.\-]+$/,
            tokenRe: new RegExp(
                '(' + ASM_BASE_TOKENS_PREFIX +
                '|\\b(?:offset|align|mut|param|result|local|global|memory|table|type|func|export|import|i32|i64|f32|f64|v128)\\b' +
                '|\\$[A-Za-z0-9_$.\\-]+' +
                '|' + ASM_BASE_TOKENS_SUFFIX + ')',
                'gi'
            )
        }
    };

    function tokenizeOperands(text, archKey) {
        if (!text) {
            return '';
        }
        var spec = ARCH_OPERAND_SPECS[archKey] || ARCH_OPERAND_SPECS.x86;
        var re = spec.tokenRe;
        re.lastIndex = 0;
        var out = '';
        var last = 0;
        var m;
        while ((m = re.exec(text)) !== null) {
            if (m.index > last) {
                out += escapeHtml(text.slice(last, m.index));
            }
            var tok = m[0];
            var cls = null;
            if (tok.charAt(0) === '"' || tok.charAt(0) === '.' || /^\$L[A-Za-z0-9_@$.]*$/.test(tok)) {
                cls = 'asm-label';
            } else if (spec.metaRe.test(tok)) {
                cls = 'asm-meta';
            } else if (spec.vecRe && spec.vecRe.test(tok)) {
                cls = 'asm-vec-reg';
            } else if (spec.regRe.test(tok)) {
                cls = 'asm-reg';
            } else if (/^#?-?(?:0[xX][0-9a-fA-F]+|\d+)$/.test(tok)) {
                cls = 'asm-num';
            } else if (/^[\[\](),+:*\-/{}<>=!]$/.test(tok)) {
                cls = 'asm-punct';
            } else if (/^[A-Za-z_][A-Za-z0-9_]*$/.test(tok)) {
                cls = 'asm-sym';
            }

            if (cls) {
                out += '<span class="' + cls + '">' + escapeHtml(tok) + '</span>';
            } else {
                out += escapeHtml(tok);
            }
            last = m.index + tok.length;
        }
        if (last < text.length) {
            out += escapeHtml(text.slice(last));
        }
        return out;
    }

    function highlightAsmLine(rawLine, archKey) {
        var parts = splitAsmComment(rawLine);
        var code = parts[0];
        var comment = parts[1];
        var out = '';

        var leadMatch = code.match(/^(\s*)(.*)$/);
        var indent = leadMatch ? leadMatch[1] : '';
        var rest = leadMatch ? leadMatch[2] : code;
        out += escapeHtml(indent);

        if (rest.length > 0) {
            var isDirective = /^\.(?:quad|long|word|byte|zero|ascii|asciz|string|align|p2align|globl|type|size|section|text|data|rodata|cfi_[a-z0-9_]+|file|loc)\b/i.test(rest);
            var labelMatch = !isDirective
                ? rest.match(/^("(?:[^"]+)"|[A-Za-z_.?@$](?:[A-Za-z0-9_$.?@<>*,()& ]|::)*):(?!:)(.*)$/)
                : null;
            var procMatch = !labelMatch ? rest.match(/^([A-Za-z_$.?@][A-Za-z0-9_$.?@<>]*)\s+(PROC|ENDP)\b(.*)$/i) : null;

            if (labelMatch) {
                out += '<span class="asm-label">' + escapeHtml(labelMatch[1] + ':') + '</span>';
                out += tokenizeOperands(labelMatch[2], archKey);
            } else if (procMatch) {
                out += '<span class="asm-label">' + escapeHtml(procMatch[1]) + '</span>';
                var betweenProc = rest.slice(procMatch[1].length, rest.length - procMatch[2].length - procMatch[3].length);
                out += escapeHtml(betweenProc);
                out += '<span class="asm-meta">' + escapeHtml(procMatch[2]) + '</span>';
                out += tokenizeOperands(procMatch[3], archKey);
            } else {
                var pfxMatch = archKey === 'x86'
                    ? rest.match(/^([A-Za-z0-9_]+)(\s+)([A-Za-z_][A-Za-z0-9_.]*)(.*)$/)
                    : null;
                if (pfxMatch && X86_PREFIX_RE.test(pfxMatch[1])) {
                    out += '<span class="asm-meta">' + escapeHtml(pfxMatch[1]) + '</span>';
                    out += escapeHtml(pfxMatch[2]);
                    var pfxOp = pfxMatch[3];
                    var pfxOps = pfxMatch[4];
                    var pfxOpCls = classifyMnemonic(pfxOp, archKey, pfxOps);
                    out += '<span class="' + pfxOpCls + '">' + escapeHtml(pfxOp) + '</span>';
                    out += tokenizeOperands(pfxOps, archKey);
                } else {
                    var opMatch = rest.match(/^(\.?[A-Za-z_][A-Za-z0-9_.]*(?:[+-](?=\s|$))?)(.*)$/);
                    if (opMatch) {
                        var op = opMatch[1];
                        var operands = opMatch[2];
                        var opCls = classifyMnemonic(op, archKey, operands);
                        out += '<span class="' + opCls + '">' + escapeHtml(op) + '</span>';
                        out += tokenizeOperands(operands, archKey);
                    } else {
                        out += tokenizeOperands(rest, archKey);
                    }
                }
            }
        }

        if (comment.length > 0) {
            out += '<span class="asm-comment">' + escapeHtml(comment) + '</span>';
        }
        return out;
    }

    function processFragment(fragment) {
        if (!fragment || fragment.getAttribute('data-raze-hl') === '1') {
            return;
        }
        fragment.setAttribute('data-raze-hl', '1');

        var isCppHighlighted = Boolean(
            fragment.querySelector('span.keyword, span.keywordtype, span.keywordflow, span.preprocessor, span.stringliteral, a.code')
        );
        if (isCppHighlighted) {
            enhanceCppFragment(fragment);
            return;
        }

        var lineNodes = fragment.querySelectorAll('div.line');
        if (!lineNodes.length) {
            return;
        }

        var rawLines = [];
        for (var i = 0; i < lineNodes.length; i++) {
            rawLines.push(lineNodes[i].textContent || '');
        }

        var arch = detectAsmArch(rawLines);
        if (!arch) {
            return;
        }

        fragment.classList.add('raze-asm');
        fragment.setAttribute('data-arch', arch.label);

        for (var j = 0; j < lineNodes.length; j++) {
            lineNodes[j].innerHTML = highlightAsmLine(rawLines[j], arch.key);
        }
    }

    function ensureAsmRuntimeStyle() {
        if (typeof document === 'undefined' || !document.head || document.getElementById('raze-asm-runtime-style')) {
            return;
        }
        var style = document.createElement('style');
        style.id = 'raze-asm-runtime-style';
        style.textContent =
            'div.fragment.raze-asm{padding-top:12px !important;}' +
            'div.fragment.raze-asm::before{content:attr(data-arch);position:static !important;display:table !important;top:auto !important;left:auto !important;margin:0 0 8px 0 !important;background-color:#221617;color:#f0c47a;border:1px solid #5c2624;border-radius:4px;padding:2px 8px;font-family:var(--font-family-monospace,monospace);font-size:11px;font-weight:600;letter-spacing:0.04em;line-height:1.4;pointer-events:none;user-select:none;}' +
            'div.fragment.raze-asm div.line{white-space:pre !important;word-break:normal !important;overflow-wrap:normal !important;text-indent:0 !important;padding-left:0 !important;}' +
            '.asm-comment{color:#78756f;font-style:italic;}' +
            '.asm-label{color:#e5b567;font-weight:600;}' +
            '.asm-simd-op{color:#f05c56;font-weight:600;}' +
            '.asm-flow-op{color:#e69148;font-weight:600;}' +
            '.asm-bit-op{color:#d482eb;font-weight:600;}' +
            '.asm-op{color:#5ec4b6;font-weight:500;}' +
            '.asm-sym{color:#c9a97c;}' +
            '.asm-vec-reg{color:#f0c47a;}' +
            '.asm-reg{color:#7ab3cc;}' +
            '.asm-meta{color:#a79ac2;}' +
            '.asm-num{color:#8ec07c;}' +
            '.asm-punct{color:#8c8882;}';
        document.head.appendChild(style);
    }

    function initRazeHighlight() {
        ensureAsmRuntimeStyle();
        var fragments = document.querySelectorAll('div.fragment');
        for (var i = 0; i < fragments.length; i++) {
            try {
                processFragment(fragments[i]);
            } catch (e) {
            }
        }
    }

    if (typeof module !== 'undefined' && module.exports) {
        module.exports = {
            detectAsmArch: detectAsmArch,
            highlightAsmLine: highlightAsmLine,
            classifyMnemonic: classifyMnemonic,
            isFlowMnemonic: isFlowMnemonic,
            isBitMnemonic: isBitMnemonic,
            isSimdMnemonic: isSimdMnemonic,
            tokenizeOperands: tokenizeOperands,
            splitAsmComment: splitAsmComment,
            collectLocalCppTypes: collectLocalCppTypes,
            tokenizeCppPlainText: tokenizeCppPlainText,
            classifyQualifiedAnchor: classifyQualifiedAnchor,
            enhanceCppFragment: enhanceCppFragment,
            isNamespaceName: isNamespaceName,
            isTypeName: isTypeName,
            KNOWN_OPTIONS: KNOWN_OPTIONS
        };
        return;
    }

    if (document.readyState === 'loading') {
        document.addEventListener('DOMContentLoaded', initRazeHighlight);
    } else {
        initRazeHighlight();
    }
    window.addEventListener('load', initRazeHighlight);
    window.addEventListener('pageshow', initRazeHighlight);
})();

