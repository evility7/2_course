// ex_1 
function mergeEventIds(firstSchedule, secondSchedule) {
    let arr = (firstSchedule || []).concat(secondSchedule || []);
    return arr.reduce((lastelement, nextelement) => lastelement.concat(nextelement), []);
}

const firstSchedule = [
  [101, 102],
  [103],
  [104, 105],
];

const secondSchedule = [
  [201],
  [202, 203],
];

// console.log(mergeEventIds(firstSchedule, secondSchedule));

// ex_2
function sumParticipants(data) {
    if (!Array.isArray(data)) return data;
    return data.reduce((suma, element) => Array.isArray(element) ? suma + sumParticipants(element) : suma + element, 0);
}

const participants = [
  12,
  [5, 8],
  [3, [7, 10]],
  [],
];

// console.log(sumParticipants(participants));
// ex_3
const events = [
  {
    title: 'Frontend Meetup',
    category: 'education',
    participants: 45,
    capacity: 60,
  },
  {
    title: 'Campus Run',
    category: 'sport',
    participants: 30,
    capacity: 30,
  },
  {
    title: 'JavaScript Workshop',
    category: 'education',
    participants: 18,
    capacity: 25,
  },
  {
    title: 'Music Evening',
    category: 'culture',
    participants: 70,
    capacity: 100,
  },
];

function groupAvailableEvents(events) {
    let result = events.filter(event => event.participants < event.capacity);
    let arr = result.reduce((last, next) => {
        if (!last[next.category]) {
            last[next.category] = [];
        }
        last[next.category].push(next);
        return last;
    }, {});

    console.log(arr['education'][1].title);
    return result;
}

console.log(groupAvailableEvents(events));

// ex_4
function analyzeEventTitle(title) {
    if (!title || typeof title !== 'string') {
        return { wordCount: 0, largestWord: "", averageLength: 0 };
    }
    let result = title.trim().split(/\s+/);
    
    if (result.length === 1 && result[0] === "") {
        result = [];
    }

    return {
        wordCount: getCountOfWords(result),
        largestWord: getLargestWord(result),
        averageLength: getAverageLenWord(result),
    };
}

function getLargestWord(arr) {
    if (arr.length === 0) return "";
    let largestWord = arr[0];
    for (let el of arr) {
        if (el.length > largestWord.length) {
            largestWord = el;
        }
    }
    return largestWord;
}

function getCountOfWords(arr) {
    return arr.length;
}

function getAverageLenWord(arr) {
    if (arr.length === 0) return 0;
    let totalChars = arr.reduce((suma, el) => suma + el.length, 0);
    return (totalChars / arr.length).toFixed(2);
}
// console.log(analyzeEventTitle('Hello   Word JavaScript'))

// ex_5
const defaultSettings = {
  theme: 'light',
  language: 'ru',
  pageSize: 10,
};

const userSettings = {
  theme: 'dark',
  pageSize: 20,
};

const sessionSettings = {
  language: 'en',
};

const result = mergeSettings(
  defaultSettings,
  userSettings,
  sessionSettings
);

function mergeSettings(...settings) {
    return Object.assign({}, ...settings);
}

let res = mergeSettings(defaultSettings, userSettings, sessionSettings);

// console.log(res);

// ex_6
const storages = [
  {
    user: 'Анна',
    used: 45,
    limit: 60,
  },
  {
    user: 'Максим',
    used: 100,
    limit: 100,
  },
];

//createStorageReport(storages, 10);

function createStorageBar(used, limit, length) {
    // data verification
    if(
        typeof used !== 'number' || used < 0 ||
        typeof limit !== 'number' || limit <= 0 ||
        typeof length !== 'number' || length <= 0 || !Number.isInteger(length)
        || used > limit) {
        return 'Некорректные данные';
        }
    const fullness = Math.round((used / limit) * length);

    return '#'.repeat(fullness) + '_'.repeat(length - fullness);
}

function createStorageReport (storages, length) {
    if (!Array.isArray(storages)) {
        return [];
    }

    return storages.map(storage => {
        const bar = createStorageBar(storage.used, storage.limit, length);
        
        if (bar == 'Некорректные данные') {
            return `${storage.user}: ${bar}`;
        }

        const percent = Math.round((storage.used / storage.limit) * 100);

        return `${storage.user}: [${bar}] ${percent}%`;
    })
}

// console.log(createStorageReport(storages, 10));
