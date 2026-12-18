(function () {
    function initRazeUi() {
        var titleArea = document.getElementById('titlearea');
        var sideNav = document.getElementById('side-nav');

        if (titleArea && !document.getElementById('raze-header-actions')) {
            var actions = document.createElement('div');
            actions.id = 'raze-header-actions';
            actions.className = 'raze-header-actions';

            var ghLink = document.createElement('a');
            ghLink.className = 'raze-github-btn';
            ghLink.href = 'https://github.com/Midoritotoro/raze';
            ghLink.target = '_blank';
            ghLink.rel = 'noopener noreferrer';
            ghLink.setAttribute('aria-label', 'RAZE on GitHub');
            ghLink.innerHTML =
                '<svg viewBox="0 0 16 16" width="16" height="16" aria-hidden="true" fill="currentColor">' +
                '<path d="M8 0C3.58 0 0 3.58 0 8c0 3.54 2.29 6.53 5.47 7.59.4.07.55-.17.55-.38 ' +
                '0-.19-.01-.82-.01-1.49-2.01.37-2.53-.49-2.69-.94-.09-.23-.48-.94-.82-1.13-.28-.15-.68-.52-.01-.53' +
                '.63-.01 1.08.58 1.23.82.72 1.21 1.87.87 2.33.66.07-.52.28-.87.51-1.07-1.78-.2-3.64-.89-3.64-3.95 ' +
                '0-.87.31-1.59.82-2.15-.08-.2-.36-1.02.08-2.12 0 0 .67-.21 2.2.82.64-.18 1.32-.27 2-.27s1.36.09 ' +
                '2 .27c1.53-1.04 2.2-.82 2.2-.82.44 1.1.16 1.92.08 2.12.51.56.82 1.27.82 2.15 0 3.07-1.87 3.75' +
                '-3.65 3.95.29.25.54.73.54 1.48 0 1.07-.01 1.93-.01 2.2 0 .21.15.46.55.38A8.01 8.01 0 0 0 16 8' +
                'c0-4.42-3.58-8-8-8Z"/></svg>' +
                '<span class="raze-github-label">GitHub</span>';
            actions.appendChild(ghLink);

            if (sideNav) {
                var menuBtn = document.createElement('button');
                menuBtn.type = 'button';
                menuBtn.id = 'raze-menu-btn';
                menuBtn.className = 'raze-menu-btn';
                menuBtn.setAttribute('aria-label', 'Toggle navigation');
                menuBtn.setAttribute('aria-expanded', 'false');
                menuBtn.innerHTML =
                    '<svg viewBox="0 0 24 24" width="18" height="18" aria-hidden="true" fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round">' +
                    '<line x1="3" y1="6" x2="21" y2="6"/><line x1="3" y1="12" x2="21" y2="12"/><line x1="3" y1="18" x2="21" y2="18"/></svg>' +
                    '<span class="raze-menu-label">Menu</span>';
                actions.appendChild(menuBtn);
            }

            titleArea.appendChild(actions);
        }

        if (sideNav && !document.getElementById('raze-drawer-backdrop')) {
            var backdrop = document.createElement('div');
            backdrop.id = 'raze-drawer-backdrop';
            backdrop.className = 'raze-drawer-backdrop';
            document.body.appendChild(backdrop);

            var drawerHeader = document.createElement('div');
            drawerHeader.className = 'raze-drawer-header';

            var drawerTitle = document.createElement('span');
            drawerTitle.className = 'raze-drawer-title';
            drawerTitle.textContent = 'Navigation';

            var closeBtn = document.createElement('button');
            closeBtn.type = 'button';
            closeBtn.className = 'raze-drawer-close';
            closeBtn.setAttribute('aria-label', 'Close navigation');
            closeBtn.innerHTML = '&times;';

            drawerHeader.appendChild(drawerTitle);
            drawerHeader.appendChild(closeBtn);
            sideNav.insertBefore(drawerHeader, sideNav.firstChild);

            function setDrawerOpen(open) {
                document.body.classList.toggle('raze-drawer-open', open);
                var btn = document.getElementById('raze-menu-btn');
                if (btn) {
                    btn.setAttribute('aria-expanded', open ? 'true' : 'false');
                }
            }

            var menuToggle = document.getElementById('raze-menu-btn');
            if (menuToggle) {
                menuToggle.addEventListener('click', function () {
                    setDrawerOpen(!document.body.classList.contains('raze-drawer-open'));
                });
            }

            backdrop.addEventListener('click', function () {
                setDrawerOpen(false);
            });

            closeBtn.addEventListener('click', function () {
                setDrawerOpen(false);
            });

            document.addEventListener('keydown', function (ev) {
                if (ev.key === 'Escape' && document.body.classList.contains('raze-drawer-open')) {
                    setDrawerOpen(false);
                }
            });

            var navTree = document.getElementById('nav-tree');
            if (navTree) {
                navTree.addEventListener('click', function (ev) {
                    if (window.innerWidth <= 768 && ev.target && ev.target.closest('a')) {
                        setDrawerOpen(false);
                    }
                });
            }

            window.addEventListener('resize', function () {
                if (window.innerWidth > 768 && document.body.classList.contains('raze-drawer-open')) {
                    setDrawerOpen(false);
                }
            });
        }
    }

    if (document.readyState === 'loading') {
        document.addEventListener('DOMContentLoaded', initRazeUi);
    } else {
        initRazeUi();
    }
})();

