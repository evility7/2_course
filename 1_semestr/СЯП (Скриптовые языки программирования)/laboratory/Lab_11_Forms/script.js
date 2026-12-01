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
    #description;
    #access;
    #mediaContent;

    constructor(id, title, description = '', access = 'private', initialArray = []) {
        this.#playlistId = id;
        this.#playlistTitle = title;
         this.#description = description;
        this.#access = access;
        this.#mediaContent = [];
        initialArray.forEach(item => this.addItem(item));
    }

    get id() { return this.#playlistId; }
    get title() { return this.#playlistTitle; }
    set title(newTitle) { this.#playlistTitle = newTitle; }

    get description() { return this.#description; }
    get access() { return this.#access; }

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

    hasItem(id) {
        return this.#mediaContent.some(item => item.id === id);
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

    toJSON() {
        return {
            id: this.#playlistId,
            title: this.#playlistTitle,
            description: this.#description,
            access: this.#access,
            trackIds: this.#mediaContent.map(item => item.id) // сохраняем только ID треков
        };
    }

        static fromJSON(data, catalog) {
        const playlist = new Playlist(
            data.id,
            data.title,
            data.description || '',
            data.access || 'private'
        );

        if (Array.isArray(data.trackIds)) {
            data.trackIds.forEach(trackId => {
                const track = catalog.find(item => item.id === trackId);
                if (track) {
                    playlist.addItem(track);
                }
            });
        }

        return playlist;
    }
}

class Player {
    constructor(tracks = []) {
        this._tracks = [...tracks];
        this._currentTrackIndex = 0;
        this._volume = 50;
        this.isPlaying = false;
        this.currentPosition = 0;
        this.timerId = null;
    }

    get tracks() {
        return this._tracks;
    }

    get currentTrack() {
        return this._tracks[this._currentTrackIndex] || null;
    }

    get volume() {
        return this._volume;
    }

    set volume(value) {
        const numValue = Number(value);
        if (Number.isInteger(numValue) && numValue >= 0 && numValue <= 100) {
            this._volume = numValue;
            updatePlayerUI();
        } else {
            console.log('Громкость должна быть целым числом от 0 до 100');
        }
    }

    get status() {
        const state = this.isPlaying ? 'Воспроизведение' : 'Пауза';
        const track = this.currentTrack;
        if (!track) return 'Плейлист пуст';
        return `Состояние: ${state} | Трек: ${track.executor} — ${track.title} | Громкость: ${this._volume}%`;
    }

    seek(seconds) {
        if(!this.currentTrack) return;

        const newPosition = Number(seconds);
        if (newPosition >= 0 && newPosition <= this.currentTrack.duration) {
            this.currentPosition = newPosition;
            updatePlayerUI();
        }
    }

    // ex3
    startTimer() {
        if (this.timerId !== null) return;

        this.timerId = setInterval(() => {
            if (!this.currentTrack) return;

            this.currentPosition++;

            if (this.currentPosition >= this.currentTrack.duration) {
                this.next();

                const allCards = document.querySelectorAll('.track-card');

                allCards.forEach((card) => {
                const trackId = card.dataset.trackId;
                const btnPlay = card.querySelector('.track-play');

                if(trackId == player.currentTrack.id) {
                    btnPlay.textContent = 'Pause';
                }
                 else {
                    btnPlay.textContent = 'Play';
                }           
            });
            }
            else {
                updatePlayerUI();
            }
        }, 1000);
    }

    stopTimer() {
        clearInterval(this.timerId);
        this.timerId = null;
    }

    play() {
        if (this.tracks.length === 0) return;
        if (this.isPlaying) return;

        this.isPlaying = true;
        this.startTimer();
        updatePlayerUI();
    }

    pause() {
        this.isPlaying = false;
        this.stopTimer();
        updatePlayerUI();
    }

    next() {
        this.stopTimer();
        this.isPlaying = false;
        this.currentPosition = 0;

        if (this._tracks.length === 0) return;

        if (this._currentTrackIndex >= this._tracks.length - 1) {
            this._currentTrackIndex = 0;
        } else {
            this._currentTrackIndex++;
        }

        this.play();
        updatePlayerUI();
    }

    previous() {
        this.stopTimer();
        this.isPlaying = false;
        this.currentPosition = 0;

        if (this._tracks.length === 0) return;

        if (this._currentTrackIndex <= 0) {
            this._currentTrackIndex = this.tracks.length - 1;
        } else {
            this._currentTrackIndex--;
        }

        this.play();
        updatePlayerUI();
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

    const deleteButton = document.createElement('button');
    deleteButton.classList.add('track-delete');
    deleteButton.textContent = 'Delete';
    buttonsContainer.append(deleteButton);

    const favButton = document.createElement('button');
    favButton.classList.add('track-favorite');
    favButton.textContent = '★';

    if (favoriteTrackIds.has(track.id)) {
        favButton.classList.add('active');
        favButton.title = 'Убрать из избранного';
    } else {
        favButton.title = 'Добавить в избранное';
    }

    buttonsContainer.append(favButton);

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
    const playlistTitle = document.getElementById('active-playlist-title');
    playlistTitle.textContent = playlist.title;

    const playlistDescription = document.getElementById('active-playlist-desc');
    playlistDescription.textContent = playlist.description;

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

        const delBtn = document.createElement('button');
        delBtn.classList.add('playlist-track-delete');
        delBtn.type = 'button';
        delBtn.textContent = 'X';

        element.append(id, info, duration, delBtn);
        fragment.append(element);
    });

    playlistContainer.append(fragment);
}

function formatTime(seconds) {
    const mins = Math.floor(seconds / 60).toString().padStart(2, '0');
    const secs = (seconds % 60).toString().padStart(2, '0');
    return `${mins}:${secs}`;
}

function updatePlayerUI() {
    const track = player.currentTrack;

    const titleEl = document.getElementById('player-title');
    const artistEl = document.getElementById('player-artist');
    const statusEl = document.getElementById('player-status');
    const coverEl = document.getElementById('player-cover');
    const playPauseBtn = document.getElementById('play-pause-btn');
    const progressSlider = document.getElementById('progress-slider');
    const timeCurrent = document.getElementById('time-current');
    const timeTotal = document.getElementById('time-total');
    const volumeSlider = document.getElementById('volume-slider');
    const volumePercent = document.getElementById('volume-percent');

    if (playPauseBtn) {
        playPauseBtn.textContent = player.isPlaying ? '⏸' : '▶';
    }

    if (volumeSlider) volumeSlider.value = player.volume;
    if (volumePercent) volumePercent.textContent = `${player.volume}%`;

    if (!track) {
        if (titleEl) titleEl.textContent = 'Трек не выбран';
        if (artistEl) artistEl.textContent = '—';
        if (statusEl) statusEl.textContent = 'Статус: Остановлен';
        return;
    }

    if (titleEl) titleEl.textContent = track.title;
    if (artistEl) artistEl.textContent = track.executor;
    if (statusEl) statusEl.textContent = `Статус: ${player.isPlaying ? 'Воспроизведение' : 'Пауза'}`;
    if (coverEl) coverEl.src = track.coverPath || DEFAULT_COVER;

    if (progressSlider) {
        progressSlider.max = track.duration;
        progressSlider.value = player.currentPosition;
    }
    if (timeCurrent) timeCurrent.textContent = formatTime(player.currentPosition);
    if (timeTotal) timeTotal.textContent = track.formattedDuration;
}

const buttonCardEvents = function(e) {
    const buttonPlay = e.target.closest('.track-play');
    const buttonAdd = e.target.closest('.track-add');
    const buttonDelete = e.target.closest('.track-delete');
    const buttonFav = e.target.closest('.track-favorite');

    if (!buttonPlay && !buttonAdd && !buttonDelete && !buttonFav) return;

    const card = e.target.closest('.track-card');
    const trackId = Number(card.dataset.trackId);
    const selectTrack = appCatalog.find(track => track.id == trackId);

    if(!selectTrack) return;

    if (buttonPlay) {

        if(player.currentTrack.id == trackId) {
            if(!player.isPlaying) {
                player.play();
                buttonPlay.textContent = "Pause";
            }
            else {
                buttonPlay.textContent = "Play";
                player.pause();
            }
        }
        else {
            const prevCard = tracks_catalog.querySelector(`[data-track-id="${player.currentTrack.id}"]`);
            if (prevCard) {
                const prevBtn = prevCard.querySelector('.track-play');
                if (prevBtn) prevBtn.textContent = "Play";
            }

            const trackIndex = player.tracks.findIndex(track => track.id === trackId);
                if (trackIndex === -1) return;

            player._currentTrackIndex = trackIndex;
            player.currentPosition = 0;
            player.play();
            buttonPlay.textContent = "Pause";
        }
    }

    else if (buttonAdd) {
        const activePlaylist = playlists.get(activePlaylistId);
        if (!activePlaylist) return;

        if (activePlaylist.hasItem(trackId)) {
            errorContainer.textContent = `Ошибка: композиция «${selectTrack.title}» уже добавлена в плейлист`;
            return;
        }

        errorContainer.textContent = '';

        activePlaylist.addItem(selectTrack);
        renderPlaylist(activePlaylist);
        saveState();
    }
    
    else if (buttonDelete) {
        const activePlaylist = playlists.get(activePlaylistId);
        if (!activePlaylist) return;

        if (activePlaylist.hasItem(trackId)) {
            activePlaylist.removeItem(trackId);
            renderPlaylist(activePlaylist);
            saveState();
        } 
    }
    else if (buttonFav) {
        if (favoriteTrackIds.has(trackId)) {
            favoriteTrackIds.delete(trackId);
            buttonFav.classList.remove('active');
            buttonFav.title = 'Добавить в избранное';
        } else {
            favoriteTrackIds.add(trackId);
            buttonFav.classList.add('active');
            buttonFav.title = 'Убрать из избранного';
        }

        const favCheckbox = document.getElementById('favorites-only-checkbox');
        if (favCheckbox && favCheckbox.checked) {
            filterTracks();
        }

        saveState();
    }
}

const BtnPrevious = function() {
    player.previous();

    const allCards = document.querySelectorAll('.track-card');

    allCards.forEach((card) => {
        const trackId = card.dataset.trackId;
        const btnPlay = card.querySelector('.track-play');

        if(trackId == player.currentTrack.id) {
            btnPlay.textContent = 'Pause';
        }
        else {
            btnPlay.textContent = 'Play';
        }
    })
}

const BtnNext = function() {
    player.next();

    const allCards = document.querySelectorAll('.track-card');

    allCards.forEach((card) => {
        const trackId = card.dataset.trackId;
        const btnPlay = card.querySelector('.track-play');

        if(trackId == player.currentTrack.id) {
            btnPlay.textContent = 'Pause';
        }
        else {
            btnPlay.textContent = 'Play';
        }
    })
}

const BtnPlay = function() {
    if (!player.currentTrack) return;

    const allCards = document.querySelectorAll('.track-card');
    let cardButtonPlay;

    allCards.forEach((card) => {
        const trackId = Number(card.dataset.trackId);
        if(trackId == player.currentTrack.id) {
            cardButtonPlay = card.querySelector('.track-play');
        }
        });
    
    if(!player.isPlaying) {
        player.play();

        if (cardButtonPlay) {
            cardButtonPlay.textContent = "Pause";
        }
    }
    else {
        if (cardButtonPlay) {
            cardButtonPlay.textContent = "Play";
        }
        player.pause();
    }
}

const filterTracks = function() {
    const searchQuery = document.getElementById('search-input').value.trim().toLowerCase();
    const genre = document.getElementById('genre-filter').value.toLowerCase();
    const sortParam = document.getElementById('sort-select').value;
    const onlyFavorites = document.getElementById('favorites-only-checkbox')?.checked;

    let filteredCatalog = [...appCatalog];

    if (onlyFavorites) {
        filteredCatalog = filteredCatalog.filter((track) => favoriteTrackIds.has(track.id));
    }

    if (searchQuery !== '') {
        filteredCatalog = filteredCatalog.filter((track) => 
            track.title.toLowerCase().includes(searchQuery) ||
            track.executor.toLowerCase().includes(searchQuery)
        )
    }

    if (genre !== 'all') {
        filteredCatalog = filteredCatalog.filter((track) => track.genre.toLowerCase() == genre);
    }

    if (sortParam == 'title') {
        filteredCatalog.sort((a, b) => a.title.localeCompare(b.title));
    }
    else if (sortParam == 'duration') {
        filteredCatalog.sort((a, b) => a.duration - b.duration);
    }

    renderCatalog(filteredCatalog);

    if (player.isPlaying && player.currentTrack) {
        const activeBtn = document.querySelector(`.track-card[data-track-id="${player.currentTrack.id}"] .track-play`);
        if (activeBtn) activeBtn.textContent = 'Pause';
    }
}

function debounce(callback, delay) {
    let timer = null;

    return function(...args) {
    if (timer != null) {
        clearTimeout(timer);
    }

    timer = setTimeout(() => {
        callback();
        timer = null;
    }, delay);
}
}

// обработчики событий
const tracks_catalog = document.getElementById('catalog-container');
tracks_catalog.addEventListener('click', buttonCardEvents);



const prevBtn = document.getElementById('prev-btn');
const nextBtn = document.getElementById('next-btn');
const playBtn = document.getElementById('play-pause-btn');

prevBtn.addEventListener('click', BtnPrevious);
nextBtn.addEventListener('click', BtnNext);
playBtn.addEventListener('click', BtnPlay);



const progressSlider = document.getElementById('progress-slider');

progressSlider.addEventListener('input', (e) => {
    player.seek(e.target.value);
})

const genreFilter = document.getElementById('genre-filter');
genreFilter.addEventListener('change', filterTracks);

const sortSelect = document.getElementById('sort-select');
sortSelect.addEventListener('change', () => {
    filterTracks();
    saveState();
});



const search = document.getElementById('search-input');
search.addEventListener('input', debounce(filterTracks, 500));

const volumeSlider = document.getElementById('volume-slider');

volumeSlider.addEventListener('input', (e) => {
    player.volume = volumeSlider.value;
    saveState();
})

// ex_1
const form = document.getElementById('create-playlist-form');
const errorContainer = document.getElementById('playlist-form-error');

form.addEventListener('submit', (e) => 
{
    e.preventDefault();

    const formData = new FormData(form);
    const name = formData.get('name').trim();
    const description = formData.get('description').trim();
    const access = formData.get('access');

    if (!name) {
        errorContainer.textContent = 'Ошибка: название плейлиста не задано';
        return;
    }

    if (name.length < 2 || name.length > 40) {
        errorContainer.textContent = 'Ошибка: название должно содержать от 2 до 40 символов';
        return;
    }

    const isDublicate = Array.from(playlists.values())
            .some(pl => pl.title.toLowerCase() == name.toLowerCase());

    if (isDublicate) {
        errorContainer.textContent = 'Ошибка: плейлист с таким названием уже существует';
        return;
    }

    const id = 'pl_' + Date.now();
    const newPlaylist = new Playlist(id, name, description, access);

    playlists.set(id, newPlaylist);

    form.reset();
    errorContainer.textContent = "";
    
    renderPlaylistsList();
    saveState();
})

// ex_2
const deleteButton = document.getElementById('delete-playlist-btn');

deleteButton.addEventListener('click', () => {
    playlists.delete(activePlaylistId);

    if (playlists.size === 0) {
        const newId = 'pl_' + Date.now();
        const emptyPlaylist = new Playlist(newId, 'Новый плейлист', '', 'private');
        playlists.set(newId, emptyPlaylist);
        activePlaylistId = newId;
    } else {
        activePlaylistId = playlists.keys().next().value;
    }

    renderPlaylistsList();
    saveState();
});

function renderPlaylistsList() {
    const select = document.getElementById('playlist-select');

    select.textContent = "";

    playlists.forEach((playlist, id) => {
        const option = document.createElement('option');
        option.value = id;
        option.textContent = playlist.title;
        if (id === activePlaylistId) {
            option.selected = true;
        }
        select.append(option);
    });

    const activePlaylist = playlists.get(activePlaylistId);
    if (activePlaylist) {

        renderPlaylist(activePlaylist);
        saveState();
    }
}

const select = document.getElementById('playlist-select');
const renameButton = document.getElementById('rename-playlist-btn');

select.addEventListener('change', (e) => {
    activePlaylistId = e.target.value;
    const activePlaylist = playlists.get(activePlaylistId);

    renderPlaylist(activePlaylist);
    saveState();
})

renameButton.addEventListener('click', () => {
    const activePlaylist = playlists.get(activePlaylistId);
    if (!activePlaylist) return;

    errorContainer.textContent = '';
    let inputName = prompt('Введите новое название плейлиста (2–40 символов):', activePlaylist.title);

    if (inputName === null) return;

    inputName = inputName.trim();

    if (inputName.length < 2 || inputName.length > 40) {
        errorContainer.textContent = 'Ошибка: название должно содержать от 2 до 40 символов';
        return;
    }

    const isDuplicate = Array.from(playlists.values())
        .some(pl => pl.id !== activePlaylist.id && pl.title.toLowerCase() === inputName.toLowerCase());

    if (isDuplicate) {
        errorContainer.textContent = 'Ошибка: плейлист с таким названием уже существует';
        return;
    }

    activePlaylist.title = inputName;

    saveState();
    renderPlaylistsList();
})

const playlistContainer = document.getElementById('playlist-container');

playlistContainer.addEventListener('click', (e) => {
    const delBtn = e.target.closest('.playlist-track-delete');
    if (!delBtn) return;

    const itemElement = delBtn.closest('.playlist-item');
    const trackId = Number(itemElement.dataset.trackId);
    const activePlaylist = playlists.get(activePlaylistId);
    if (!activePlaylist) return;

    if (activePlaylist.hasItem(trackId)) {
        activePlaylist.removeItem(trackId);
        renderPlaylist(activePlaylist);
    }

    saveState();
});

//ex_3
const favCheckbox = document.getElementById('favorites-only-checkbox');
if (favCheckbox) {
    favCheckbox.addEventListener('change', filterTracks);
}
// см создание карточки, кнопки карточки, фильтрация

//ex_4
// см структуру Playlist
const STORAGE_KEY = 'musicPlayerState';

function saveState() {
    const state = {
        playlists: Array.from(playlists.entries()),
        favoriteTrackIds: Array.from(favoriteTrackIds),
        activePlaylistId: activePlaylistId,
        volume: player.volume,
        sort: document.getElementById('sort-select').value
    };

    localStorage.setItem(STORAGE_KEY, JSON.stringify(state));
}

//ex_5
// см структуру Playlist
function loadState() {
    const rawData = localStorage.getItem(STORAGE_KEY);

    if (!rawData) {
        const initialPlaylist = new Playlist('default', 'Мой плейлист', '', 'private');
        playlists.set(initialPlaylist.id, initialPlaylist);
        activePlaylistId = initialPlaylist.id;
        return;
    }

    try {
        const data = JSON.parse(rawData);

        playlists.clear();
        if (Array.isArray(data.playlists)) {
            data.playlists.forEach(([id, plData]) => {
                const restoredPlaylist = Playlist.fromJSON(plData, appCatalog);
                playlists.set(id, restoredPlaylist);
            });
        }

        if (playlists.size === 0) {
            const initialPlaylist = new Playlist('default', 'Мой плейлист', '', 'private');
            playlists.set(initialPlaylist.id, initialPlaylist);
        }

        if (data.activePlaylistId && playlists.has(data.activePlaylistId)) {
            activePlaylistId = data.activePlaylistId;
        } else {
            activePlaylistId = playlists.keys().next().value;
        }

        favoriteTrackIds.clear();
        if (Array.isArray(data.favoriteTrackIds)) {
            data.favoriteTrackIds.forEach(trackId => {
                // Добавляем в Set только те ID, которые существуют в каталоге
                if (appCatalog.some(track => track.id === trackId)) {
                    favoriteTrackIds.add(trackId);
                }
            });
        }

        if (typeof data.volume === 'number') {
            player.volume = data.volume;
        }

        const sortEl = document.getElementById('sort-select');
        if (sortEl && data.sort) {
            sortEl.value = data.sort;
        }
    } catch (error) {
        console.error('Ошибка при восстановлении из localStorage:', error);
        const initialPlaylist = new Playlist('default', 'Мой плейлист', '', 'private');
        playlists.set(initialPlaylist.id, initialPlaylist);
        activePlaylistId = initialPlaylist.id;
    }
}


const appCatalog = [
    new Track(1, 'Midnight City', 243, 'M83', 'Hurry Up, We\'re Dreaming', 'Synthwave', 'imges/track1.png'),
    new Track(2, 'Instant Crush', 337, 'Daft Punk', 'Random Access Memories', 'Electropop'), 
    new Track(3, 'Intro', 128, 'The xx', null, 'Indie Pop'), 
    new Track(4, 'Somebody Told Me', 197, 'Motionless In White', 'Scoring The End', 'Rock', 'imges/track2.jpg')
];

let playlists = new Map();
const favoriteTrackIds = new Set();
let activePlaylistId = null;

const player = new Player(appCatalog);

loadState();

filterTracks();   
renderPlaylistsList();
updatePlayerUI();

