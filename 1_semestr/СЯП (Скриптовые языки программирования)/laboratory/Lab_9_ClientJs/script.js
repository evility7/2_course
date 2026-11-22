class MediaContent {
    #id;
    #title;
    #duration;
    #filepath;
    #isAvailable;
    static #createdCount = 0;

    constructor(id, title, duration, filepath = '', isAvailable = true) {
        if (!id || !title || duration <= 0) {
            throw new Error("Невалидные данные для создания MediaContent");
        }
        this.#id = id;
        this.#title = title;
        this.#duration = duration;
        this.#filepath = filepath;
        this.#isAvailable = isAvailable;
        MediaContent.#createdCount++;
    }

    get id() { return this.#id; }
    get title() { return this.#title; }
    get duration() { return this.#duration; }
    get filepath() { return this.#filepath; }
    
    get isAvailable() { return this.#isAvailable; }
    set isAvailable(value) { this.#isAvailable = Boolean(value); }

    get formattedDuration() {
        const minutes = Math.floor(this.#duration / 60).toString().padStart(2, '0');
        const seconds = (this.#duration % 60).toString().padStart(2, '0');
        return `${minutes}:${seconds}`;
    }

    getInfo() {
        return `Контент: ${this.#title}, Продолжительность: ${this.formattedDuration}`;
    }

    static getCreatedCount() {
        return MediaContent.#createdCount;
    }
}

class Track extends MediaContent {
    #executor;
    #album;
    #genre;
    #coverPath;

    constructor(id, title, duration, executor, album = null, genre = 'Не указан', coverPath = null, filepath = '', isAvailable = true) {
        super(id, title, duration, filepath, isAvailable);
        this.#executor = executor;
        this.#album = album;
        this.#genre = genre;
        this.#coverPath = coverPath;
    }

    get executor() { return this.#executor; }
    get album() { return this.#album; }
    get genre() { return this.#genre; }
    get coverPath() { return this.#coverPath; }

    getInfo() {
        return `Composition: ${this.title} — ${this.#executor}, ${this.formattedDuration}`;
    }
}

class Playlist {
    #playlistId;
    #playlistTitle;
    #mediaContent;

    constructor(id, title, initialArray = []) {
        this.#playlistId = id;
        this.#playlistTitle = title;
        this.#mediaContent = [];
        initialArray.forEach(item => this.addItem(item));
    }

    get id() { return this.#playlistId; }
    get title() { return this.#playlistTitle; }
    get items() { return [...this.#mediaContent]; } 
    get itemsCount() { return this.#mediaContent.length; }

    addItem(item) {
        if (item instanceof MediaContent) {
            this.#mediaContent.push(item);
        }
    }

    removeItem(id) {
        this.#mediaContent = this.#mediaContent.filter(item => item.id !== id);
    }

    clear() {
        this.#mediaContent = [];
    }

    getTotalDuration() {
        const totalSeconds = this.#mediaContent.reduce((sum, item) => sum + item.duration, 0);
        const minutes = Math.floor(totalSeconds / 60).toString().padStart(2, '0');
        const seconds = (totalSeconds % 60).toString().padStart(2, '0');
        return `${minutes}:${seconds}`;
    }
}

const DEFAULT_COVER = 'imges/bace_img.jpg';

function createTrackCard(track) {
    let card = document.createElement('div');
    card.classList.add('track-card');
    card.dataset.trackId = track.id;

    const img = document.createElement('img');
    img.classList.add('track-cover');
    img.src = track.coverPath || DEFAULT_COVER;
    img.alt = 'Обложка';
    card.append(img);

    const title = document.createElement('h3');
    title.classList.add('track-title');
    title.textContent = track.title;
    card.append(title);

    const artist = document.createElement('p');
    artist.classList.add('track-meta');
    artist.textContent = `Исполнитель: ${track.executor || 'Неизвестно'}`;
    card.append(artist);

    const album = document.createElement('p');
    album.classList.add('track-meta');
    album.textContent = `Альбом: ${track.album || 'Неизвестно'}`;
    card.append(album);

    const genre = document.createElement('p');
    genre.classList.add('track-meta');
    genre.textContent = `Жанр: ${track.genre || 'Не указан'}`;
    card.append(genre);

    const duration = document.createElement('p');
    duration.classList.add('track-meta');
    duration.textContent = `Длительность: ${track.formattedDuration}`;
    card.append(duration);

    const buttonsContainer = document.createElement('div');
    buttonsContainer.classList.add('track-buttons');

    const buttonPlay = document.createElement('button');
    buttonPlay.classList.add('track-play');
    buttonPlay.textContent = 'Play';
    buttonsContainer.append(buttonPlay);

    const buttonAddToPlaylist = document.createElement('button');
    buttonAddToPlaylist.classList.add('track-add');
    buttonAddToPlaylist.textContent = 'Add';
    buttonsContainer.append(buttonAddToPlaylist);

    card.append(buttonsContainer);

    return card;
}

function renderCatalog(tracks) {
    const catalogCount = document.getElementById('catalog-count');
    catalogCount.textContent = tracks.length;

    const catalog = document.getElementById('catalog-container');
    catalog.textContent = "";

    if (!tracks || tracks.length === 0) {
        const emptyMessage = document.createElement('div');
        emptyMessage.classList.add('empty-message');
        emptyMessage.textContent = "Каталог треков пуст";
        catalog.append(emptyMessage);
        return;
    }

    const fragment = document.createDocumentFragment();
    tracks.forEach(track => {
        fragment.append(createTrackCard(track));
    });

    catalog.append(fragment);
}

function renderPlaylist(playlist) {
    const playlistCount = document.getElementById('playlist-count');
    playlistCount.textContent = playlist.itemsCount;

    const playlistContainer = document.getElementById('playlist-container');
    playlistContainer.textContent = "";

    const playlistDuration = document.getElementById('playlist-duration');
    playlistDuration.textContent = playlist.getTotalDuration();

    if (playlist.itemsCount === 0) {
        const emptyMessage = document.createElement('div');
        emptyMessage.classList.add('empty-message');
        emptyMessage.textContent = 'В плейлисте пока нет композиций';
        playlistContainer.append(emptyMessage);
        return;
    }

    const fragment = document.createDocumentFragment();

    playlist.items.forEach((item, index) => {
        const element = document.createElement('div');
        element.classList.add('playlist-item');
        element.dataset.trackId = item.id;

        const id = document.createElement('span');
        id.classList.add('item-id');
        id.textContent = index + 1;

        const info = document.createElement('div');
        info.classList.add('item-info');

        const title = document.createElement('p');
        title.classList.add('item-title');
        title.textContent = item.title;

        const artist = document.createElement('p');
        artist.classList.add('item-artist');
        artist.textContent = item.executor;

        info.append(title, artist);

        const duration = document.createElement('p');
        duration.classList.add('item-duration');
        duration.textContent = item.formattedDuration;

        const deleteButton = document.createElement('button');
        deleteButton.classList.add('item-delete');
        deleteButton.textContent = 'удалить';

        element.append(id, info, duration, deleteButton);
        fragment.append(element);
    });

    playlistContainer.append(fragment);
}

const appCatalog = [
    new Track(1, 'Midnight City', 243, 'M83', 'Hurry Up, We\'re Dreaming', 'Synthwave', 'imges/track1.png'),
    new Track(2, 'Instant Crush', 337, 'Daft Punk', 'Random Access Memories', 'Electropop'), 
    new Track(3, 'Intro', 128, 'The xx', null, 'Indie Pop'), 
    new Track(4, 'Somebody Told Me', 197, 'Motionless In White', 'Scoring The End', 'Rock', 'imges/track2.jpg')
];

const myPlaylist = new Playlist(10, 'Моя подборка');

renderCatalog(appCatalog);

myPlaylist.addItem(appCatalog[0]); // Добавит первый трек (Midnight City)
myPlaylist.addItem(appCatalog[3]); // Добавит четвертый трек (Somebody Told Me)

renderPlaylist(myPlaylist);