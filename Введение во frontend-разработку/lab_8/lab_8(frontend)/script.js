'use strict';

// Базовый уровень: приветствие, биография, друзья, галерея, расписание.
function initGreeting() {
    const button = document.getElementById('greet-button');
    if (!button) return;
    const dialog = document.querySelector('#greet-dialog');
    button.addEventListener('click', () => dialog.showModal());
    document.querySelector('#greet-close').addEventListener('click', () => {
        dialog.close();
    });
}

// Общая функция для двух переключателей видимости.
function initToggle(buttonId, contentId, showText, hideText) {
    const button = document.getElementById(buttonId);
    const content = document.getElementById(contentId);
    if (!button || !content) return;

    function update() {
        button.textContent = content.hidden ? showText : hideText;
        button.setAttribute('aria-expanded', String(!content.hidden));
    }

    button.addEventListener('click', () => {
        content.hidden = !content.hidden;
        update();
    });
    update();
}

function initFriends() {
    const button = document.querySelector('#friend-toggle');
    if (!button) return;
    const form = document.querySelector('#friend-form');
    const input = document.querySelector('#friend-name');
    const list = document.querySelector('#friends-list');
    const error = document.querySelector('#friend-error');
    const status = document.querySelector('#friend-status');
    form.noValidate = true;

    button.addEventListener('click', () => {
        form.hidden = !form.hidden;
        button.setAttribute('aria-expanded', String(!form.hidden));
        if (!form.hidden) input.focus();
    });
    form.addEventListener('submit', (event) => {
        event.preventDefault();
        const name = input.value.trim();
        if (!name) {
            error.textContent = 'Введите имя друга.';
            return;
        }
        // Ввод пользователя добавляется как текст, а не HTML.
        const item = document.createElement('li');
        item.textContent = name;
        list.appendChild(item);
        status.textContent = 'Друг добавлен: ' + name;
        error.textContent = '';
        form.reset();
        form.hidden = true;
        button.setAttribute('aria-expanded', 'false');
        button.focus();
    });
}

// Один компонент одновременно реализует миниатюры и карусель.
function initGallery() {
    const image = document.querySelector('#slide-image');
    if (!image) return;
    const caption = document.querySelector('#slide-caption');
    const thumbs = document.querySelectorAll('[data-slide]');
    const slides = [
        { src: 'https://avatars.mds.yandex.net/i?id=707f4339253ec9a0a488201c2956fe3215e0a8ff-5227398-images-thumbs&n=13', title: 'Программирование' },
        { src: 'https://avatars.mds.yandex.net/i?id=291d02ff0b73cb065e6006dd99824ed5cd3dc18e-5906493-images-thumbs&n=13', title: 'Волейбол' },
        { src: 'https://avatars.mds.yandex.net/i?id=8f6e7adee6f6a2d15b7f33c5ecf8cc2fd396f39c-10696775-images-thumbs&n=13', title: 'Компьютерные игры' }
    ];
    let index = 0;

    function showSlide(number) {
        // Циклический переход: с последнего на первый и наоборот.
        index = (number + slides.length) % slides.length;
        image.src = slides[index].src;
        image.alt = slides[index].title;
        caption.textContent = slides[index].title + ' — ' +
            (index + 1) + ' / ' + slides.length;
        thumbs.forEach((thumb, i) => {
            thumb.setAttribute('aria-pressed', String(i === index));
        });
    }

    document.querySelector('#prev-slide').addEventListener('click', () => {
        showSlide(index - 1);
    });
    document.querySelector('#next-slide').addEventListener('click', () => {
        showSlide(index + 1);
    });
    thumbs.forEach((thumb) => {
        thumb.addEventListener('click', () => {
            showSlide(Number(thumb.dataset.slide));
        });
    });
    showSlide(0);
}

// Средний уровень: валидация, часы и переключение темы.
function initFeedback() {
    const form = document.querySelector('#feedback-form');
    if (!form) return;
    const status = document.querySelector('#feedback-status');
    const fields = [
        { id: 'fb-name', check: (el) => el.value.trim().length >= 2,
            message: 'Введите имя (не менее 2 символов).' },
        { id: 'fb-email', check: (el) =>
            /^[^\s@]+@[^\s@]+\.[^\s@]+$/.test(el.value.trim()),
            message: 'Введите корректный email.' },
        { id: 'fb-topic', check: (el) => el.value.trim() !== '',
            message: 'Укажите тему обращения.' },
        { id: 'fb-msg', check: (el) => el.value.trim() !== '',
            message: 'Введите сообщение.' },
        { id: 'fb-consent', check: (el) => el.checked,
            message: 'Подтвердите согласие.' }
    ];

    function validate(field) {
        const element = document.getElementById(field.id);
        const error = document.getElementById(field.id + '-error');
        const valid = field.check(element);
        error.textContent = valid ? '' : field.message;
        element.setAttribute('aria-invalid', String(!valid));
        return valid;
    }

    fields.forEach((field) => {
        const element = document.getElementById(field.id);
        element.addEventListener('input', () => {
            status.textContent = '';
            if (element.hasAttribute('aria-invalid')) validate(field);
        });
    });
    form.addEventListener('submit', (event) => {
        event.preventDefault();
        let valid = true;
        let firstError = null;
        fields.forEach((field) => {
            if (!validate(field)) {
                valid = false;
                if (!firstError) firstError = document.getElementById(field.id);
            }
        });
        status.textContent = valid
            ? 'Данные успешно проверены! Отправка на сервер не выполняется.'
            : 'Исправьте ошибки под полями.';
        status.classList.toggle('success', valid);
        if (firstError) firstError.focus();
    });
    form.addEventListener('reset', () => {
        fields.forEach((field) => {
            document.getElementById(field.id + '-error').textContent = '';
            document.getElementById(field.id).removeAttribute('aria-invalid');
        });
        status.textContent = '';
        status.classList.remove('success');
    });
}

function initClock() {
    const clock = document.querySelector('#clock');
    if (!clock) return;
    function updateClock() {
        clock.textContent = new Date().toLocaleTimeString('ru-RU');
    }
    updateClock();
    setInterval(updateClock, 1000);
}

function initTheme() {
    const button = document.querySelector('#theme-toggle');
    if (!button) return;
    const key = 'lab8-theme';
    // Если браузер запрещает хранилище, тема работает до перезагрузки.
    try {
        if (localStorage.getItem(key) === 'dark') {
            document.body.classList.add('dark-theme');
        }
    } catch (error) { /* Хранилище недоступно. */ }

    function update() {
        const dark = document.body.classList.contains('dark-theme');
        button.textContent = dark ? 'Светлая тема' : 'Тёмная тема';
        button.setAttribute('aria-pressed', String(dark));
    }
    button.addEventListener('click', () => {
        const dark = document.body.classList.toggle('dark-theme');
        try {
            localStorage.setItem(key, dark ? 'dark' : 'light');
        } catch (error) { /* Переключение уже выполнено. */ }
        update();
    });
    update();
}

// Повышенный уровень: список дел с сохранением в localStorage.
function initTodo() {
    const form = document.querySelector('#todo-form');
    if (!form) return;
    const input = document.querySelector('#todo-input');
    const list = document.querySelector('#todo-list');
    const count = document.querySelector('#todo-count');
    const error = document.querySelector('#todo-error');
    const storage = document.querySelector('#todo-storage');
    const key = 'lab8-tasks';
    let tasks = [];

    try {
        const saved = JSON.parse(localStorage.getItem(key) || '[]');
        if (Array.isArray(saved)) {
            tasks = saved.filter((task) => task &&
                typeof task.text === 'string' && typeof task.done === 'boolean');
        }
    } catch (exception) {
        storage.textContent = 'Не удалось прочитать сохранённые задачи.';
    }

    function save() {
        try {
            localStorage.setItem(key, JSON.stringify(tasks));
            storage.textContent = 'Список сохранён в браузере.';
        } catch (exception) {
            storage.textContent = 'Хранилище недоступно. Задачи не сохранятся.';
        }
    }

    function render() {
        list.textContent = '';
        tasks.forEach((task, i) => {
            const item = document.createElement('li');
            const label = document.createElement('label');
            const checkbox = document.createElement('input');
            const title = document.createElement('span');
            const remove = document.createElement('button');
            checkbox.type = 'checkbox';
            checkbox.checked = task.done;
            title.textContent = task.text;
            item.classList.toggle('completed', task.done);
            remove.type = 'button';
            remove.textContent = 'Удалить';
            remove.setAttribute('aria-label', 'Удалить: ' + task.text);
            label.appendChild(checkbox);
            label.appendChild(title);
            item.appendChild(label);
            item.appendChild(remove);
            list.appendChild(item);

            checkbox.addEventListener('change', () => {
                task.done = checkbox.checked;
                item.classList.toggle('completed', task.done);
                save();
                updateCount();
            });
            remove.addEventListener('click', () => {
                tasks.splice(i, 1);
                save();
                render();
            });
        });
        updateCount();
    }

    function updateCount() {
        const finished = tasks.filter((task) => task.done).length;
        count.textContent = 'Всего: ' + tasks.length +
            ' | Выполнено: ' + finished;
    }

    form.addEventListener('submit', (event) => {
        event.preventDefault();
        const text = input.value.trim();
        if (!text) {
            error.textContent = 'Введите название задачи.';
            return;
        }
        tasks.push({ text: text, done: false });
        input.value = '';
        error.textContent = '';
        save();
        render();
        input.focus();
    });
    render();
}

// Учебная карта: координаты относительно области, без внешнего API.
function initMap() {
    const area = document.querySelector('#map-area');
    if (!area) return;
    const marker = document.querySelector('#map-marker');
    const output = document.querySelector('#map-coordinates');

    area.addEventListener('click', (event) => {
        const rect = area.getBoundingClientRect();
        const x = event.detail === 0 ? 50 :
            Math.max(0, Math.min(100, (event.clientX - rect.left) / rect.width * 100));
        const y = event.detail === 0 ? 50 :
            Math.max(0, Math.min(100, (event.clientY - rect.top) / rect.height * 100));
        marker.style.left = x + '%';
        marker.style.top = y + '%';
        marker.hidden = false;
        output.textContent = 'Координаты: X = ' + x.toFixed(1) +
            '%, Y = ' + y.toFixed(1) + '%';
    });
    document.querySelector('#map-clear').addEventListener('click', () => {
        marker.hidden = true;
        output.textContent = 'Координаты: метка не установлена.';
    });
}

function initStudentSearch() {
    const input = document.querySelector('#student-search');
    if (!input) return;
    const rows = document.querySelectorAll('#students-table tbody tr');
    const count = document.querySelector('#student-count');
    input.addEventListener('input', () => {
        const query = input.value.trim().toLowerCase().replace(/ё/g, 'е');
        let visible = 0;
        rows.forEach((row) => {
            const name = row.cells[1].textContent.toLowerCase().replace(/ё/g, 'е');
            row.hidden = !name.includes(query);
            if (!row.hidden) visible++;
        });
        count.textContent = 'Найдено: ' + visible + ' из ' + rows.length;
    });
}

// Анимация блоков при первом попадании в область видимости.
function initScrollAnimation() {
    if (!('IntersectionObserver' in window)) return;
    const elements = document.querySelectorAll('main section, main aside');
    const observer = new IntersectionObserver((entries) => {
        entries.forEach((entry) => {
            if (entry.isIntersecting) {
                entry.target.classList.add('is-visible');
                observer.unobserve(entry.target);
            }
        });
    }, { threshold: 0, rootMargin: '0px 0px -24px 0px' });
    elements.forEach((element) => {
        element.classList.add('reveal-on-scroll');
        observer.observe(element);
    });
}

// Общий файл подключён перед </body>. На страницах, где блока нет,
// соответствующая функция завершает работу без обращения к null.
initGreeting();
initToggle('bio-toggle', 'bio-details',
    'Показать подробности', 'Скрыть подробности');
initFriends();
initGallery();
initToggle('schedule-toggle', 'schedule-table',
    'Показать расписание', 'Скрыть расписание');
initFeedback();
initClock();
initTheme();
initTodo();
initMap();
initStudentSearch();
initScrollAnimation();
