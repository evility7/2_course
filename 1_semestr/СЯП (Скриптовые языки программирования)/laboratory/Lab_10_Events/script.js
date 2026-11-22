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

        element.append(id, info, duration);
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
const player = new Player(appCatalog);

renderCatalog(appCatalog);
renderPlaylist(myPlaylist);
updatePlayerUI();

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

// ex_1
const buttonCardEvents = function(e) {
    const buttonPlay = e.target.closest('.track-play');
    const buttonAdd = e.target.closest('.track-add');
    const buttonDelete = e.target.closest('.track-delete');

    if (!buttonPlay && !buttonAdd && !buttonDelete) return;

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
        if (!myPlaylist.items.some(track => track.id === trackId)) {
            myPlaylist.addItem(selectTrack);
            renderPlaylist(myPlaylist);
        }
    }
    
    else if (buttonDelete) {
        if (myPlaylist.items.some(track => track.id === trackId)) {
            myPlaylist.removeItem(trackId);
            renderPlaylist(myPlaylist);
        }
    } 
}

// ex_2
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

// ex 4
const filterTracks = function() {
    const searchQuery = document.getElementById('search-input').value.trim().toLowerCase();
    const genre = document.getElementById('genre-filter').value.toLowerCase();
    const sortParam = document.getElementById('sort-select').value;

    let filteredCatalog = [...appCatalog];
    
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

// ex 5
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
sortSelect.addEventListener('change', filterTracks);



const search = document.getElementById('search-input');
search.addEventListener('input', debounce(filterTracks, 500));

const volumeSlider = document.getElementById('volume-slider');

volumeSlider.addEventListener('input', (e) => {
    player.volume = volumeSlider.value;
})