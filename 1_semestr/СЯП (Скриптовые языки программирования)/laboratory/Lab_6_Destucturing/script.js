// ex1
const coordinates = [53.902284, 27.561831, 215];

function showLocation(latitude, longitude, altitude = 0) {
// console.log(`Широта: ${latitude}, Долгота: ${longitude}, Высота: ${altitude}`);
}

showLocation(...coordinates);

// ex2
const user = {
  id: 17,
  firstName: 'Анна',
  lastName: 'Ковалева',
  email: 'anna@example.com',
  role: 'student',
  isActive: true,
};

const {id: userId, firstName: name, lastName: surname, avatar = 'default-avatar.png', ...userDetails} = user;
let admin = {
    ...user,
    role: 'admin',
    permissions: ['read', 'create', 'edit'],
}
// console.log('Переменные после деструктуризации:');
// console.log({ userId, name, surname, avatar });
// console.log('Остальные детали (userDetails):', userDetails);

// console.log('\nНовый объект admin:', admin);
// console.log('Исходный объект user не изменился:', user);

// ex3
const event = {
  id: 101,
  title: 'Frontend Meetup',
  category: 'education',
  location: {
    building: {
      name: 'Главный корпус',
      address: {
        city: 'Минск',
        street: 'ул. Свердлова',
        buildingNumber: '13а',
      },
    },
    room: {
      number: '305',
      floor: 3,
    },
  },
  schedule: {
    date: '2026-10-15',
    time: {
      start: '18:00',
      end: '20:30',
    },
  },
  organizer: {
    profile: {
      firstName: 'Мария',
      lastName: 'Соколова',
      contacts: {
        email: 'maria@example.com',
        phone: '+375291234567',
      },
    },
  },
  participants: [
    {
      id: 1,
      name: 'Анна',
      status: 'confirmed',
    },
    {
      id: 2,
      name: 'Иван',
      status: 'waiting',
    },
    {
      id: 3,
      name: 'Ольга',
      status: 'confirmed',
    },
  ],
};

const {
  id,
  title: nameEvent,
  location: {
    building: {
      name: buildingName, 
      address: { city, street, buildingNumber }
    },
    room: { number: roomNumber, floor }
  },
  schedule: {
    date,
    time: { start, end }
  },
  organizer: {
    profile: {
      firstName,
      lastName,
      contacts: { email }
    }
  },
  participants
} = event;

console.log(`${nameEvent} пройдёт ${date} с ${start} до ${end} по адресу: ${city}, ${street}, ${buildingNumber}, ${buildingName}, аудитория ${roomNumber}. Организатор: ${firstName} ${surname}.`)

let isConfirmed = participants.filter(({status}) => status === 'confirmed').map(({name}) => name);

// console.log(isConfirmed);

// ex4
const profile = {
  id: 7,
  name: 'Ирина',
  settings: {
    theme: 'light',
    language: 'ru',
    notifications: {
      email: true,
      push: true,
      sms: false,
    },
  },
};

const updatedProfile = {
    ...profile,
    name: 'Ирина Петрова',
    settings: {
        ...profile.settings,
        theme: 'dark',
        notifications: {
        ...profile.settings.notifications,
        push: false,
        }
    }
}

// console.log(updatedProfile);

// ex5
const events = [
  {
    id: 1,
    title: 'JavaScript Meetup',
    category: 'education',
    participants: 35,
  },
  {
    id: 2,
    title: 'University Run',
    category: 'sport',
    participants: 48,
  },
];

const newEvent = {
  id: 3,
  title: 'Design Workshop',
  category: 'education',
  participants: 20,
};

const eventsWithNewEvent = [...events, newEvent];

function updateEvent(events, eventId, changes) {
    return events.map(event => {
        if (event.id === eventId) {
            return {...event, ... changes};
        }
        return event;
    });
}

const updatedEvents = updateEvent(
  eventsWithNewEvent,
  2,
  {
    title: 'Autumn University Run',
    participants: 55,
  }
);

console.log(updatedEvents);

// ex6
function calculateAverage(...values) {
    const incorrectData = values.filter(element => !Number.isFinite(element));
    if (values.length == 0 || incorrectData.length > 0) {
        return 'Некорректные данные';
    }

    return values.reduce((suma, element) => suma += element, 0) / values.length;
}

// console.log(calculateAverage(8, 9, 10));

const numbers = [1, 2, 3, 4, 5, 6, 7, 8, 9];

// console.log(calculateAverage(...numbers));

// ex7
const data = {
  project: {
    info: {
      name: 'Digital Space',
      version: '2.4.0',
      authors: [
        {
          id: 1,
          profile: {
            name: 'Анна',
            contacts: {
              email: 'anna@example.com',
              social: {
                telegram: '@anna_dev',
              },
            },
          },
        },
        {
          id: 2,
          profile: {
            name: 'Иван',
            contacts: {
              email: 'ivan@example.com',
              social: {
                telegram: '@ivan_dev',
              },
            },
          },
        },
      ],
    },
    settings: {
      interface: {
        language: 'ru',
        theme: {
          name: 'dark',
          colors: {
            primary: '#6c5ce7',
          },
        },
      },
      features: {
        registration: true,
        notifications: true,
        analytics: false,
      },
    },
    statistics: {
      users: {
        total: 1250,
        activity: {
          today: 145,
          week: 684,
          month: 1027,
        },
      },
    },
  },
};

let {
project: {
    info: {
      name: projectName,
      version,
      authors: [
        {
          profile: {
            name: firstAuthorName,
            contacts: {
              email: firstAuthorEmail,
              social: { telegram }
            }
          },
          ...firstAuthor
        },
        ...otherAuthors 
      ],
    },
    settings: {
      interface: {
        language,
        theme: {
          name: themeName,
          colors: {
            primary: primaryColor,
            secondary: secondaryColor = '#ffffff', // Значение по умолчанию
          },
        },
      },
      features: {
        registration,
        notifications,
      },
    },
    statistics: {
      users: {
        total: totalUsers,
        activity: {
          today,
          week,
          month,
        },
      },
    },
  },
} = data;
