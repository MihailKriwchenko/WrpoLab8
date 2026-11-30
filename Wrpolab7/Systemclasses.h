#pragma once
// Лабораторная работа 6. Вариант 13 "Система Команда разработчиков"
// Реализация классов предметной области
#include <string>
#include <vector>
#include <iostream>
#include <sstream>
#include <stdexcept>

namespace Lab6
{
    // ===================== Человек (базовый класс) =====================
    class Person
    {
    protected:                       // видны в этом классе и в наследниках
        std::string lastName;        // Фамилия
        std::string firstName;       // Имя
        std::string middleName;      // Отчество

    public:
        Person(const std::string& lastName = "", const std::string& firstName = "",
            const std::string& middleName = "")
            : lastName(lastName), firstName(firstName), middleName(middleName)
        {
        }

        virtual ~Person() = default;

        // Геттеры и сеттеры
        std::string GetLastName() const { return lastName; }
        std::string GetFirstName() const { return firstName; }
        std::string GetMiddleName() const { return middleName; }
        void SetLastName(const std::string& value) { lastName = value; }
        void SetFirstName(const std::string& value) { firstName = value; }
        void SetMiddleName(const std::string& value) { middleName = value; }

        // Возвращает ФИО одной строкой
        std::string GetFIO() const
        {
            return lastName + " " + firstName + " " + middleName;
        }

        // Информация о человеке (переопределяется в наследниках)
        virtual std::string About() const { return GetFIO(); }
    };

    // ===================== Заказчик =====================
    class Customer : public Person
    {
    private:
        std::string company;  // Организация
        std::string phone;    // Телефон

    public:
        Customer(const std::string& lastName = "", const std::string& firstName = "",
            const std::string& middleName = "", const std::string& company = "",
            const std::string& phone = "")
            : Person(lastName, firstName, middleName), company(company), phone(phone)
        {
        }

        std::string GetCompany() const { return company; }
        std::string GetPhone() const { return phone; }
        void SetCompany(const std::string& value) { company = value; }
        void SetPhone(const std::string& value) { phone = value; }

        std::string About() const override
        {
            return GetFIO() + ", организация: " + company + ", тел.: " + phone;
        }
    };

    // ===================== Работа (позиция в ТЗ) =====================
    class Work
    {
    private:
        std::string name;          // Название работы
        std::string qualification; // Требуемая квалификация
        int specialistsCount;      // Сколько нужно специалистов
        double plannedHours;       // Плановые часы на одного специалиста

    public:
        Work(const std::string& name = "", const std::string& qualification = "",
            int specialistsCount = 1, double plannedHours = 0.0)
            : name(name), qualification(qualification),
            specialistsCount(specialistsCount), plannedHours(plannedHours)
        {
            if (specialistsCount < 1)
                throw std::invalid_argument("Количество специалистов должно быть не меньше 1");
            if (plannedHours < 0)
                throw std::invalid_argument("Количество часов не может быть отрицательным");
        }

        std::string GetName() const { return name; }
        std::string GetQualification() const { return qualification; }
        int GetSpecialistsCount() const { return specialistsCount; }
        double GetPlannedHours() const { return plannedHours; }

        std::string Print() const
        {
            std::ostringstream out;
            out << name << " | " << qualification << " | "
                << specialistsCount << " чел. | " << plannedHours << " ч";
            return out.str();
        }
    };

    // ===================== Техническое задание =====================
    class TechnicalSpecification
    {
    private:
        std::string title;       // Название ТЗ
        Customer* customer;      // Заказчик
        std::vector<Work> works; // Перечень работ

    public:
        TechnicalSpecification(const std::string& title = "", Customer* customer = nullptr)
            : title(title), customer(customer)
        {
        }

        std::string GetTitle() const { return title; }
        Customer* GetCustomer() const { return customer; }
        const std::vector<Work>& GetWorks() const { return works; }

        void AddWork(const Work& work) { works.push_back(work); }

        // Удалить работу по номеру (нумерация с 1)
        bool EraseWork(int item)
        {
            if (item < 1 || item > static_cast<int>(works.size()))
                return false;
            works.erase(works.begin() + (item - 1));
            return true;
        }

        void Clear() { works.clear(); }
        int GetCount() const { return static_cast<int>(works.size()); }

        void Print() const
        {
            std::cout << "------------------------------------------------------------\n";
            std::cout << "Техническое задание: " << title << "\n";
            std::cout << "Заказчик: " << (customer ? customer->About() : "не указан") << "\n";
            if (works.empty())
            {
                std::cout << "Перечень работ пуст!\n";
            }
            else
            {
                std::cout << "№ | Работа | Квалификация | Кол-во | Часы\n";
                int index = 1;
                for (const Work& w : works)
                    std::cout << index++ << " | " << w.Print() << "\n";
            }
            std::cout << "------------------------------------------------------------\n";
        }
    };

    class Project; // предварительное объявление

    // ===================== Разработчик =====================
    class Developer : public Person
    {
    private:
        std::string qualification; // Квалификация
        double hourlyRate;         // Ставка, руб/ч
        bool busy;                 // Занят ли на проекте
        double totalHours;         // Всего отработано часов

    public:
        Developer(const std::string& lastName = "", const std::string& firstName = "",
            const std::string& middleName = "", const std::string& qualification = "",
            double hourlyRate = 0.0)
            : Person(lastName, firstName, middleName),
            qualification(qualification), hourlyRate(0.0), busy(false), totalHours(0.0)
        {
            SetHourlyRate(hourlyRate);
        }

        std::string GetQualification() const { return qualification; }
        double GetHourlyRate() const { return hourlyRate; }
        double GetTotalHours() const { return totalHours; }
        bool IsBusy() const { return busy; }
        void SetQualification(const std::string& value) { qualification = value; }
        void SetBusy(bool value) { busy = value; }

        void SetHourlyRate(double value)
        {
            if (value < 0)
                throw std::invalid_argument("Ставка не может быть отрицательной");
            hourlyRate = value;
        }

        // Отметить часы, затраченные на проект (описан ниже, после Project)
        bool LogHours(Project& project, double hours);

        std::string About() const override
        {
            std::ostringstream out;
            out << GetFIO() << ", квалификация: " << qualification
                << ", ставка: " << hourlyRate << " руб/ч"
                << (busy ? ", занят" : ", свободен");
            return out.str();
        }
    };

    // Назначение разработчика на работу
    struct Assignment
    {
        Developer* developer;  // разработчик
        std::string workName;  // работа
        double plannedHours;   // плановые часы
        double spentHours;     // отмеченные часы
    };

    class Manager; // предварительное объявление

    // ===================== Проект =====================
    class Project
    {
    private:
        std::string name;
        TechnicalSpecification* specification;
        Manager* manager;
        std::vector<Assignment> assignments;

        // Найти назначение разработчика (служебный метод)
        Assignment* FindAssignment(const Developer* developer)
        {
            for (Assignment& a : assignments)
                if (a.developer == developer)
                    return &a;
            return nullptr;
        }

    public:
        Project(const std::string& name = "", TechnicalSpecification* specification = nullptr,
            Manager* manager = nullptr)
            : name(name), specification(specification), manager(manager)
        {
        }

        std::string GetName() const { return name; }
        TechnicalSpecification* GetSpecification() const { return specification; }
        const std::vector<Assignment>& GetAssignments() const { return assignments; }

        // Назначить только свободного разработчика нужной квалификации
        bool AssignDeveloper(Developer* developer, const Work& work)
        {
            if (developer == nullptr || developer->IsBusy())
                return false;
            if (developer->GetQualification() != work.GetQualification())
                return false;
            assignments.push_back({ developer, work.GetName(), work.GetPlannedHours(), 0.0 });
            developer->SetBusy(true);
            return true;
        }

        // Записать часы разработчика
        bool AddHours(const Developer* developer, double hours)
        {
            Assignment* a = FindAssignment(developer);
            if (a == nullptr || hours <= 0)
                return false;
            a->spentHours += hours;
            return true;
        }

        // Завершить проект - освободить разработчиков
        void Close()
        {
            for (Assignment& a : assignments)
                a.developer->SetBusy(false);
        }

        // Все ли работы обеспечены специалистами
        bool IsFullyStaffed() const
        {
            if (specification == nullptr)
                return false;
            for (const Work& w : specification->GetWorks())
            {
                int count = 0;
                for (const Assignment& a : assignments)
                    if (a.workName == w.GetName())
                        count++;
                if (count < w.GetSpecialistsCount())
                    return false;
            }
            return true;
        }

        // Плановая стоимость проекта
        double CalculateCost() const
        {
            double cost = 0.0;
            for (const Assignment& a : assignments)
                cost += a.plannedHours * a.developer->GetHourlyRate();
            return cost;
        }

        // Стоимость по фактически отмеченным часам
        double CalculateActualCost() const
        {
            double cost = 0.0;
            for (const Assignment& a : assignments)
                cost += a.spentHours * a.developer->GetHourlyRate();
            return cost;
        }

        void Print() const; // описан ниже, после Manager
    };

    // ===================== Счет =====================
    class Invoice
    {
    private:
        int number;
        std::string date;
        Customer* customer;
        std::string projectName;
        double amount;
        bool paid;

    public:
        Invoice(int number = 0, const std::string& date = "", Customer* customer = nullptr,
            const std::string& projectName = "", double amount = 0.0)
            : number(number), date(date), customer(customer),
            projectName(projectName), amount(amount), paid(false)
        {
        }

        int GetNumber() const { return number; }
        double GetAmount() const { return amount; }
        bool IsPaid() const { return paid; }
        void Pay() { paid = true; }

        void Print() const
        {
            std::cout << "------------------------------------------------------------\n";
            std::cout << "Счет № " << number << " от " << date << "\n";
            std::cout << "Заказчик: " << (customer ? customer->About() : "не указан") << "\n";
            std::cout << "Проект: " << projectName << "\n";
            std::cout << "Сумма к оплате: " << amount << " руб.\n";
            std::cout << "Статус: " << (paid ? "оплачен" : "не оплачен") << "\n";
            std::cout << "------------------------------------------------------------\n";
        }
    };

    // ===================== Менеджер =====================
    class Manager : public Person
    {
    private:
        std::string position; // Должность

    public:
        Manager(const std::string& lastName = "", const std::string& firstName = "",
            const std::string& middleName = "", const std::string& position = "Менеджер")
            : Person(lastName, firstName, middleName), position(position)
        {
        }

        std::string GetPosition() const { return position; }
        void SetPosition(const std::string& value) { position = value; }

        // Рассмотреть ТЗ и оформить проект, назначив свободных разработчиков
        Project CreateProject(const std::string& name, TechnicalSpecification& specification,
            std::vector<Developer*>& staff)
        {
            Project project(name, &specification, this);
            for (const Work& work : specification.GetWorks())
            {
                int needed = work.GetSpecialistsCount();
                for (Developer* dev : staff)
                {
                    if (needed == 0)
                        break;
                    if (project.AssignDeveloper(dev, work))
                        needed--;
                }
            }
            return project;
        }

        // Выставить Заказчику счет по стоимости проекта
        Invoice IssueInvoice(const Project& project, int number, const std::string& date) const
        {
            Customer* customer = project.GetSpecification()
                ? project.GetSpecification()->GetCustomer()
                : nullptr;
            return Invoice(number, date, customer, project.GetName(), project.CalculateCost());
        }

        std::string About() const override
        {
            return GetFIO() + ", должность: " + position;
        }
    };

    // ---------- Методы, которым нужны классы, объявленные позже ----------
    inline bool Developer::LogHours(Project& project, double hours)
    {
        if (hours <= 0)
            return false;
        if (!project.AddHours(this, hours)) // часы пишутся, только если назначен
            return false;
        totalHours += hours;
        return true;
    }

    inline void Project::Print() const
    {
        std::cout << "------------------------------------------------------------\n";
        std::cout << "Проект: " << name << "\n";
        if (specification)
            std::cout << "По ТЗ: " << specification->GetTitle() << "\n";
        if (manager)
            std::cout << "Менеджер: " << manager->GetFIO() << "\n";
        if (assignments.empty())
        {
            std::cout << "Разработчики не назначены!\n";
        }
        else
        {
            std::cout << "№ | Разработчик | Работа | План, ч | Факт, ч\n";
            int index = 1;
            for (const Assignment& a : assignments)
                std::cout << index++ << " | " << a.developer->GetFIO() << " | " << a.workName
                << " | " << a.plannedHours << " | " << a.spentHours << "\n";
        }
        std::cout << "Укомплектован: " << (IsFullyStaffed() ? "да" : "нет") << "\n";
        std::cout << "Плановая стоимость: " << CalculateCost() << " руб.\n";
        std::cout << "Фактическая стоимость: " << CalculateActualCost() << " руб.\n";
        std::cout << "------------------------------------------------------------\n";
    }
}
#pragma once
