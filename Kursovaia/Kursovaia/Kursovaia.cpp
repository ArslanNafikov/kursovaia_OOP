#include <iostream>
#include <vector>
#include <map>
#include <string>
#include <windows.h>

void setRussianLocale() {
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    setlocale(LC_ALL, "Russian");
}

using namespace std;

// Базовый абстрактный класс для всех персон
class Chelovek {
protected:
    string Imya;        // Имя пероснала
    string Familie;     // Фамилия
    string Otchectv;    // Отчество
    int age;            // Возраст
    string gender;      // Пол
    string phoneNumber; // Номер телефона
    string address;     // Адрес проживания

public:
    // Конструктор с параметрами - инициализирует все поля при создании объекта
    Chelovek(string fName, string lName, string mName, int a, string g,
        string phone, string addr)
        : Imya(fName), Familie(lName), Otchectv(mName),
        age(a), gender(g), phoneNumber(phone), address(addr) {
    }

    // Виртуальный деструктор для корректного удаления объектов наследников
    virtual ~Chelovek() {}

    // Виртуальный метод - делает класс абстрактным
    virtual void displayInfo() const = 0;  // Добавлен const

    // Метод для получения полного имени в формате "Фамилия Имя Отчество"
    virtual string getFullName() const {
        return Familie + " " + Imya + " " + Otchectv;
    }

    // Геттеры и сеттеры - обеспечивают контролируемый доступ к полям
    void setPhoneNumber(const string& phone) { phoneNumber = phone; }
    void setAddress(const string& addr) { address = addr; }
    string getPhoneNumber() const { return phoneNumber; }
    string getAddress() const { return address; }
    int getAge() const { return age; }
    string getGender() const { return gender; }
};

// Класс медицинской карты пациента
class MedicalRecord {
private:
    string recordId;               // Уникальный идентификатор карты
    string bloodType;              // Группа крови пациента
    string allergies;              // Информация об аллергиях
    string chronicZabolivanie;     // Хронические заболевания
    vector<string> visitHistory;   // История посещений - динамический массив
    vector<string> prescriptions;  // Список назначений - динамический массив

public:
    // Конструктор с параметрами по умолчанию - гибкое создание объектов
    MedicalRecord(string id, string blood = "Не указана",
        string allergy = "Нет", string diseases = "Нет")
        : recordId(id), bloodType(blood), allergies(allergy),
        chronicZabolivanie(diseases) {
    }

    // Метод добавления записи о посещении в историю
    void addVisit(const string& visit) {
        visitHistory.push_back(visit);    // Добавление в конец вектора
    }

    // Метод добавления назначения в список
    void addPrescription(const string& prescription) {
        prescriptions.push_back(prescription);    // Добавление в конец вектора
    }

    // Метод отображения полной информации медицинской карты
    void displayRecord() const {
        cout << "=== МЕДИЦИНСКАЯ КАРТА #" << recordId << " ===" << endl;
        cout << "Группа крови: " << bloodType << endl;
        cout << "Аллергии: " << allergies << endl;
        cout << "Хронические заболевания: " << chronicZabolivanie << endl;

        // Проверка на пустоту перед выводом истории посещений
        if (!visitHistory.empty()) {
            cout << "\nИстория посещений:" << endl;
            for (const auto& visit : visitHistory) {
                cout << " - " << visit << endl;
            }
        }

        // Проверка на пустоту перед выводом назначений
        if (!prescriptions.empty()) {
            cout << "\nНазначения:" << endl;
            for (const auto& prescription : prescriptions) {
                cout << " - " << prescription << endl;
            }
        }

    }
};

// Класс пациента - наследник Chelovek, демонстрирует наследование и композицию
class Patient : public Chelovek {
private:
    static int nextPatientId;             // Статическая переменная для генерации ID
    int patientId;                        // Уникальный идентификатор пациента
    string insurancePolicy;               // Номер страхового полиса
    MedicalRecord medicalRecord;          // Композиция - пациент имеет медицинскую карту
    vector<string> currentAppointments;   // Текущие записи на прием

public:
    // Конструктор пациента - вызывает конструктор базового класса
    Patient(string fName, string lName, string mName, int a, string g,
        string phone, string addr, string insurance)
        : Chelovek(fName, lName, mName, a, g, phone, addr),  // Вызов конструктора Chelovek
        patientId(nextPatientId++),  // Автоматическая генерация ID
        insurancePolicy(insurance),  // Создание медицинской карты с ID на основе patientId
        medicalRecord("MR" + to_string(patientId)) {
    }  // Создание медкарты

// Переопределение виртуального метода
    void displayInfo() const override {  // Добавлен const
        cout << "ФИО: " << getFullName() << endl;                // Использование унаследованного метода
        cout << "ID пациента: " << patientId << endl;            // Специфичное поле пациента
        cout << "Возраст: " << age << " лет" << endl;            // Унаследованное поле
        cout << "Пол: " << gender << endl;                       // Унаследованное поле
        cout << "Страховой полис: " << insurancePolicy << endl;
        cout << "Телефон: " << phoneNumber << endl;             
        cout << "Адрес: " << address << endl;
    }

    // Метод записи на прием к врачу
    void makeAppointment(const string& doctorName, const string& dateTime) {
        string appointment = "Врач: " + doctorName + " | Время: " + dateTime;
        currentAppointments.push_back(appointment);      // Добавление в список записей
        medicalRecord.addVisit("Запись на прием: " + appointment);  // Запись в историю  
        cout << ">>> Запись создана: " << appointment << endl;
    }

    // Метод отображения текущих записей
    void showAppointments() const {
        if (currentAppointments.empty()) {
            cout << "У пациента " << getFullName() << " нет текущих записей" << endl;
            return;
        }

        cout << "=== ТЕКУЩИЕ ЗАПИСИ ПАЦИЕНТА " << getFullName() << " ===" << endl;
        // Цикл с доступом по индексу для нумерации записей
        for (size_t i = 0; i < currentAppointments.size(); ++i) {
            cout << i + 1 << ". " << currentAppointments[i] << endl;
        }
    }

    // Геттеры для доступа к приватным полям
    MedicalRecord& getMedicalRecord() { return medicalRecord; }
    int getPatientId() const { return patientId; }
    string getInsurancePolicy() const { return insurancePolicy; }
};

// Класс врача
class Doctor : public Chelovek {
private:
    string specialization;                 // Специализация врача
    string roomNumber;                     // Номер кабинета
    string licenseNumber;                  // Номер лицензии
    int workExperience;                    // Стаж работы в годах
    vector<string> qualifications;         // Список квалификаций
    map<string, vector<string>> schedule;  // Расписание: дата -> список времен

public:
    // Конструктор врача
    Doctor(string fName, string lName, string mName, int a, string g,
        string phone, string addr, string spec, string room,
        string license, int exp)
        : Chelovek(fName, lName, mName, a, g, phone, addr),
        specialization(spec), roomNumber(room),
        licenseNumber(license), workExperience(exp) {
    }

    // Переопределение виртуального метода
    void displayInfo() const override { 
        cout << "=== ИНФОРМАЦИЯ О ВРАЧЕ ===" << endl;
        cout << "ФИО: " << getFullName() << endl;
        cout << "Специальность: " << specialization << endl;
        cout << "Кабинет: " << roomNumber << endl;
        cout << "Номер лицензии: " << licenseNumber << endl;
        cout << "Стаж работы: " << workExperience << " лет" << endl;
        cout << "Телефон: " << phoneNumber << endl;
        cout << "Адрес: " << address << endl;

        if (!qualifications.empty()) {
            cout << "Квалификации:" << endl;
            for (const auto& qual : qualifications) {
                cout << " - " << qual << endl;
            }
        }
    }

    // Метод добавления квалификации
    void addQualification(const string& qualification) {
        qualifications.push_back(qualification);
    }

    // Метод добавления временного слота в расписание
    void addTimeSlot(const string& date, const string& timeSlot) {
        schedule[date].push_back(timeSlot);
        cout << ">>> Добавлен временной слот: " << date << " " << timeSlot << endl;
    }

    // Метод отображения расписания на конкретную дату
    void showSchedule(const string& date) const {
        auto it = schedule.find(date);
        if (it != schedule.end()) {
            cout << "=== РАСПИСАНИЕ ВРАЧА " << getFullName() << " на " << date << " ===" << endl;
            for (const auto& slot : it->second) {
                cout << " - " << slot << endl;
            }
        }
        else {
            cout << ">>> На " << date << " записи нет" << endl;
        }
    }

    // Геттеры
    string getSpecialization() const { return specialization; }
    string getRoomNumber() const { return roomNumber; }
    string getLicenseNumber() const { return licenseNumber; }
    int getWorkExperience() const { return workExperience; }
};

// Класс администратора
class Administrator : public Chelovek {
private:
    string employeeId;    // ID сотрудника
    string department;    // Отдел работы

public:
    // Конструктор администратора
    Administrator(string fName, string lName, string mName, int a, string g,
        string phone, string addr, string empId, string dept)
        : Chelovek(fName, lName, mName, a, g, phone, addr),
        employeeId(empId), department(dept) {
    }

    // Переопределение виртуального метода
    void displayInfo() const override {  // Добавлен const
        cout << "=== ИНФОРМАЦИЯ О АДМИНИСТРАТОРЕ ===" << endl;
        cout << "ФИО: " << getFullName() << endl;
        cout << "ID сотрудника: " << employeeId << endl;
        cout << "Отдел: " << department << endl;
        cout << "Телефон: " << phoneNumber << endl;
        cout << "================================" << endl;
    }
};

// Главный класс поликлиники
class Polyclinic {
private:                                   
    string name;                           // Название поликлиники
    string address;                        // Адрес поликлиники
    string phone;                          // Телефон поликлиники
    vector<Patient> patients;              // Агрегация - пациенты
    vector<Doctor> doctors;                // Агрегация - врачи
    vector<Administrator> administrators;  // Агрегация - администраторы

public:
    // Конструктор поликлиники
    Polyclinic(string n, string addr, string ph)
        : name(n), address(addr), phone(ph) {
    }

    // Метод регистрации пациента
    void registerPatient(const Patient& patient) {
        patients.push_back(patient);
        cout << ">>> Пациент " << patient.getFullName()
            << " зарегистрирован в системе" << endl;
    }

    // Метод приема врача на работу
    void hireDoctor(const Doctor& doctor) {
        doctors.push_back(doctor);
        cout << ">>> Врач " << doctor.getFullName()
            << " принят на работу" << endl;
    }

    // Метод найма администратора
    void hireAdministrator(const Administrator& admin) {
        administrators.push_back(admin);
        cout << ">>> Администратор " << admin.getFullName()
            << " принят на работу" << endl;
    }

    // Метод поиска пациента по ID
    Patient* findPatientById(int id) {
        for (auto& patient : patients) {
            if (patient.getPatientId() == id) {
                return &patient;
            }
        }
        return nullptr;  // Пациент не найден
    }

    // Метод поиска пациента по имени
    Patient* findPatientByName(const string& name) {
        for (auto& patient : patients) {
            if (patient.getFullName().find(name) != string::npos) {
                return &patient;
            }
        }
        return nullptr;  // Пациент не найден
    }

    // Метод поиска врачей по специализации
    vector<Doctor*> findDoctorsBySpecialization(const string& specialization) {
        vector<Doctor*> result;
        for (auto& doctor : doctors) {
            if (doctor.getSpecialization() == specialization) {
                result.push_back(&doctor);
            }
        }
        return result;
    }

    // Метод генерации отчета по пациентам
    void generatePatientReport() const {
        cout << "\n=== ОТЧЕТ ПО ПАЦИЕНТАМ ПОЛИКЛИНИКИ '" << name << "' ===" << endl;
        cout << "Всего пациентов: " << patients.size() << endl;

        for (const auto& patient : patients) {
            patient.displayInfo();
        }
        cout << "=========================================" << endl;
    }

    // Метод генерации отчета по врачам
    void generateDoctorReport() const {
        cout << "\n=== ОТЧЕТ ПО ВРАЧАМ ПОЛИКЛИНИКИ '" << name << "' ===" << endl;
        cout << "Всего врачей: " << doctors.size() << endl;

        for (const auto& doctor : doctors) {
            doctor.displayInfo();
        }
        cout << "=========================================" << endl;
    }

    // Геттеры
    string getName() const { return name; }
    string getAddress() const { return address; }
    string getPhone() const { return phone; }
    size_t getPatientCount() const { return patients.size(); }  
    size_t getDoctorCount() const { return doctors.size(); }    
};

// Инициализация статической переменной
int Patient::nextPatientId = 1000;

// Функция демонстрации работы системы
void demonstratePolyclinicSystem() {
    cout << "ЗАПУСК СИСТЕМЫ АВТОМАТИЗАЦИИ ПОЛИКЛИНИКИ\n" << endl;

    // Создание поликлиники
    Polyclinic cityPolyclinic("Городская поликлиника #1",
        "ул. Центральная, 15", "+7 (800) 214-21-22");

    cout << "Создана поликлиника: " << cityPolyclinic.getName() << endl;
    cout << "Адрес: " << cityPolyclinic.getAddress() << endl;
    cout << "Телефон: " << cityPolyclinic.getPhone() << endl;

    // Создание и регистрация пациентов
    cout << "\n--- РЕГИСТРАЦИЯ ПАЦИЕНТОВ ---" << endl;
    Patient patient1("Иван", "Петров", "Сергеевич", 35, "М",
        "+7 (910) 132-13-41", "ул. Садовая, 10", "POLICY-41234");
    Patient patient2("Мария", "Иванова", "Владимировна", 28, "Ж",
        "+7 (900) 121-22-12", "ул. Лесная, 25", "POLICY-41387");
    Patient patient3("Алексей", "Сидоров", "Андреевич", 45, "М",
        "+7 (900) 503-13-32", "пр. Мира, 30", "POLICY-75342");

    cityPolyclinic.registerPatient(patient1);
    cityPolyclinic.registerPatient(patient2);
    cityPolyclinic.registerPatient(patient3);

    // Создание и прием на работу врачей
    cout << "\n--- ПРИЕМ ВРАЧЕЙ НА РАБОТУ ---" << endl;
    Doctor doctor1("Сергей", "Козлов", "Алексеевич", 40, "М",
        "+7 (900) 333-44-55", "ул. Врачей, 1", "Терапевт",
        "101", "LIC-TER-001", 12);
    Doctor doctor2("Ольга", "Николаева", "Петровна", 38, "Ж",
        "+7 (900) 666-77-88", "ул. Хирургов, 2", "Хирург",
        "205", "LIC-SUR-002", 8);
    Doctor doctor3("Анна", "Федорова", "Михайловна", 32, "Ж",
        "+7 (900) 999-00-11", "ул. Педиатров, 3", "Педиатр",
        "156", "LIC-PED-003", 6);

    // Добавление квалификаций врачам
    doctor1.addQualification("Высшая категория");
    doctor1.addQualification("Кандидат медицинских наук");
    doctor2.addQualification("Первая категория");
    doctor3.addQualification("Сертификат по неотложной педиатрии");

    cityPolyclinic.hireDoctor(doctor1);
    cityPolyclinic.hireDoctor(doctor2);
    cityPolyclinic.hireDoctor(doctor3);

    // Настройка расписания врачей
    cout << "\n--- НАСТРОЙКА РАСПИСАНИЯ ВРАЧЕЙ ---" << endl;
    doctor1.addTimeSlot("2025-10-20", "09:00-10:00");
    doctor1.addTimeSlot("2025-10-20", "10:00-11:00");
    doctor1.addTimeSlot("2025-10-20", "11:00-12:00");
    doctor1.addTimeSlot("2025-10-21", "14:00-15:00");

    doctor2.addTimeSlot("2025-10-20", "13:00-14:00");
    doctor2.addTimeSlot("2025-10-21", "10:00-11:00");

    // Создание и прием на работу администратора
    cout << "\n--- ПРИЕМ АДМИНИСТРАТОРА НА РАБОТУ ---" << endl;
    Administrator admin("Елена", "Васильева", "Игоревна", 29, "Ж",
        "+7 (900) 222-33-44", "ул. Административная, 5",
        "ADM-001", "Регистратура");
    cityPolyclinic.hireAdministrator(admin);

    // Демонстрация записи пациентов на прием
    cout << "\n--- ЗАПИСЬ ПАЦИЕНТОВ НА ПРИЕМ ---" << endl;
    patient1.makeAppointment("Козлов С.А.", "2025-10-20 09:00");
    patient1.makeAppointment("Николаева О.П.", "2025-10-21 10:00");
    patient2.makeAppointment("Козлов С.А.", "2025-10-20 10:00");
    patient3.makeAppointment("Федорова А.М.", "2025-10-20 11:00");

    // Добавление медицинских записей
    cout << "\n--- ВЕДЕНИЕ МЕДИЦИНСКИХ КАРТ ---" << endl;
    patient1.getMedicalRecord().addVisit("Диагноз: ОРВИ. Назначено: постельный режим");
    patient1.getMedicalRecord().addPrescription("Парацетамол 500мг 3 раза в день");
    patient2.getMedicalRecord().addVisit("Профилактический осмотр");

    // Демонстрация поиска пациентов
    cout << "\n--- ПОИСК ПАЦИЕНТОВ ---" << endl;
    Patient* foundPatient = cityPolyclinic.findPatientByName("Петров");
    if (foundPatient) {
        cout << "Найден пациент: " << endl;
        foundPatient->displayInfo();
    }

    // Демонстрация поиска врачей по специализации
    cout << "\n--- ПОИСК ВРАЧЕЙ ПО СПЕЦИАЛИЗАЦИИ ---" << endl;
    auto therapists = cityPolyclinic.findDoctorsBySpecialization("Терапевт");
    cout << "Найдено терапевтов: " << therapists.size() << endl;
    for (auto doctor : therapists) {
        doctor->displayInfo();
    }

    // Демонстрация расписания врача
    cout << "\n--- ПРОСМОТР РАСПИСАНИЯ ВРАЧА ---" << endl;
    doctor1.showSchedule("2025-10-20");

    // Демонстрация медицинской карты пациента
    cout << "\n--- ПРОСМОТР МЕДИЦИНСКОЙ КАРТЫ ---" << endl;
    patient1.getMedicalRecord().displayRecord();

    // Генерация отчетов
    cout << "\n--- ГЕНЕРАЦИЯ ОТЧЕТОВ ---" << endl;
    cityPolyclinic.generatePatientReport();
    cityPolyclinic.generateDoctorReport();

    // Финальная статистика
    cout << "\n=== СТАТИСТИКА СИСТЕМЫ ===" << endl;
    cout << "Поликлиника: " << cityPolyclinic.getName() << endl;
    cout << "Зарегистрировано пациентов: " << cityPolyclinic.getPatientCount() << endl;
    cout << "Работает врачей: " << cityPolyclinic.getDoctorCount() << endl;
    cout << "Демонстрация системы завершена успешно!" << endl;
}

int main() {
    setRussianLocale(); 
    demonstratePolyclinicSystem();
    return 0;
}