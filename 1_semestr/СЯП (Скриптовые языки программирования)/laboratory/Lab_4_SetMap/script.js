// ex_1
let setOfCategories = new Set(['Концерты', 'Выставки', 'Спорт', 'Фестивали']);

setOfCategories.add('Конференции');
setOfCategories.add('Мастер-классы');

function addCategory(category) {
    return setOfCategories.add(category);
}

function removeCategory(category) {
    return setOfCategories.delete(category);
}

function hasCategory(category) {
    return setOfCategories.has(category);
}

function getCategoriesCount() {
    return setOfCategories.size;
}

function getCategories() {
    return Array.from(setOfCategories).sort((a, b) => 
    a.toLowerCase().localeCompare(b.toLowerCase()));
}

// console.log('hasCategory("Спорт"):', hasCategory('Спорт'));
// console.log('getCategoriesCount():', getCategoriesCount());
// console.log('getCategories():', getCategories()); 

// ex_2
const events = [
  {
    id: 1,
    title: 'Вечер настольных игр',
    category: 'Развлечения',
    participants: 24,
    isActive: true,
  },
  {
    id: 2,
    title: 'Frontend Meetup',
    category: 'Образование',
    participants: 40,
    isActive: true,
  },
  {
    id: 3,
    title: 'Осенний забег',
    category: 'Спорт',
    participants: 18,
    isActive: false,
  },
];

function getEventFromId (array, id) {
   return array.find(event => event.id === id);
}

function findActivEvents (array) {
    return array.filter(event => event.isActive === true);
}

function filterForCategory (array, category) {
    return array.filter(event => 
        event.category.trim().toLowerCase() == category.trim().toLowerCase());
}

function getEventWithoutPersons(array) {
    return array.filter(event => event.participants === 0).length;
}

function sortForCountPersons(array) { // не изменяя исходный массив
    return array.slice().sort((a, b) => a.participants - b.participants); // по возрастанию
}

function getArrayOfTitles(array) {
    return array.map(event => event.title);
}

function gelAllPersons (array) {
    return array.reduce((counter, event) => 
        counter + event.participants, 0);
}
/*
console.log('getEventFromId(2):', getEventFromId(events, 2));
console.log('findActivEvents():', findActivEvents(events));
console.log('filterForCategory("спорт"):', filterForCategory(events, 'спорт'));
console.log('getEventWithoutPersons():', getEventWithoutPersons(events));
console.log('sortForCountPersons():', sortForCountPersons(events));
console.log('getArrayOfTitles():', getArrayOfTitles(events));
console.log('gelAllPersons():', gelAllPersons(events));
*/
// ex_3
const registrations = new Map();

registrations.set(1, {
  title: 'Вечер настольных игр',
  participants: 2,
  price: 10,
});

function AddEventInReg(id, title, participants, price) {
    if (registrations.has(id)) {
        registrations.get(id).participants += participants;
    } else {
        registrations.set(id, {title, participants, price});
    }
}

function hasRegistration(id) {
    return registrations.has(id);
}

function deleteRegistration(id) {
    registrations.delete(id);
}

function UpdateParticipants (id, persons) {
    if (registrations.has(id)) {
        registrations.get(id).participants = persons;
    } else {
        console.log('Мероприятия с данным индексом не существует');
    }
}

function UpdatePrice(id, newPrice) {
    if (registrations.has(id)) {
        registrations.get(id).price = newPrice;
    } else {
        console.log('Мероприятия с данным индексом не существует');
    }
}

function getCountEvents() {
   return registrations.size;
}

function getAllCountTickets() {
    let count = 0;
    for (const element of registrations.values()) {
       count += element.participants;
    }
  return count;
}

function getEndPrice() {
    let suma = 0;
    for (const element of registrations.values()) {
        suma += element.price * element.participants;
    }
    return suma;
}
/*
// вывод результатов
console.log('hasRegistration(1):', hasRegistration(1));
AddEventInReg(2, 'Frontend Meetup', 5, 20);
console.log('AddEventInReg(2, ...)');
UpdateParticipants(1, 4);
console.log('UpdateParticipants(1, 4)');
UpdatePrice(1, 15);
console.log('UpdatePrice(1, 15)');
console.log('getCountEvents():', getCountEvents());
console.log('getAllCountTickets():', getAllCountTickets());
console.log('getEndPrice():', getEndPrice());
deleteRegistration(2);
console.log('deleteRegistration(2) -> getCountEvents():', getCountEvents());
*/
// ex_4
const statistics = {
  education: 12,
  sport: 8,
  entertainment: 15,
};

const categories = Object.keys(statistics);
const countEvents = Object.values(statistics);

const categoryNames = {
  education: 'Образование',
  sport: 'Спорт',
  entertainment: 'Развлечения',
};
const stringKeyValue = Object.entries(statistics).map(([key, value]) =>
    `${categoryNames[key] || key}: ${value}`
);

const countOfEvents = Object.values(statistics).reduce((suma, element) => suma + element, 0);

const eventsMore10 = Object.fromEntries(Object.entries(statistics).filter(([_, count]) => count > 10));

/*
// вывод резульатов 
console.log('categories:', categories);
console.log('countEvents:', countEvents);
console.log('stringKeyValue:', stringKeyValue);
console.log('countOfEvents:', countOfEvents);
console.log('eventsMore10:', eventsMore10);
*/

// ex_5 
const cache = new WeakMap();

function getEventStatistics(event) {
    if (cache.has(event)) {
        console.log('Результат получен из кеша')
        return cache.get(event);
    }

    console.log('Выполняется расчёт');
    const maxPlaces = 50;
    const availablePlaces = Math.max(0, maxPlaces - event.participants);
    const occupancyPercent = Math.round((event.participants / maxPlaces) * 100);

    const result = {
        availablePlaces,
        occupancyPercent,
    }

    cache.set(event, result);
    return result;
}

const event = {
    title: 'Вечер настольных игр',
    category: 'Развлечения',
    participants: 24,
    isActive: true,
}

// Вывод результатов 
/*
console.log(getEventStatistics(event));
console.log(getEventStatistics(event));
console.log(getEventStatistics({ ...event })); // создание нового объекта копии
*/

let arr = new Map();

arr.set(2, {id: 3, category: "education"});
arr.set(1, {id: 2, category: "cul"});

let elements = arr.values();
for (let cat of elements) {
  console.log('категория: ',cat.category);
}
