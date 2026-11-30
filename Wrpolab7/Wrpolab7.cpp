// Лабораторная работа 7. Вариант 13 "Система Команда разработчиков"
// Приложение с интерактивным текстовым меню
#define NOMINMAX
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <cstdlib>
#include "SystemClasses.h"
#ifdef _WIN32
#include <windows.h>
#endif

using namespace Lab6;

// ===================== Вспомогательные функции ввода =====================

// Считать строку, введенную пользователем (поддерживает русские буквы в Windows)
std::string ReadLine(const std::string& prompt)
{
    std::cout << prompt;
    std::string result;
#ifdef _WIN32
    HANDLE hIn = GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(hIn, &mode)) // ввод идет с клавиатуры в консоли
    {
        std::wstring wide;
        wchar_t buffer[256];
        DWORD read = 0;
        // читаем строку в Юникоде, пока не встретим конец строки
        while (ReadConsoleW(hIn, buffer, 256, &read, nullptr) && read > 0)
        {
            wide.append(buffer, read);
            if (wide.back() == L'\n')
                break;
        }
        while (!wide.empty() && (wide.back() == L'\n' || wide.back() == L'\r'))
            wide.pop_back();
        // переводим в UTF-8, чтобы строка правильно выводилась на экран
        int size = WideCharToMultiByte(CP_UTF8, 0, wide.c_str(), (int)wide.size(),
            nullptr, 0, nullptr, nullptr);
        result.resize(size);
        WideCharToMultiByte(CP_UTF8, 0, wide.c_str(), (int)wide.size(),
            &result[0], size, nullptr, nullptr);
        return result;
    }
#endif
    std::getline(std::cin, result);
    if (!result.empty() && result.back() == '\r')
        result.pop_back();
    return result;
}

// Считать непустую строку
std::string ReadNotEmpty(const std::string& prompt)
{
    std::string s;
    do
    {
        s = ReadLine(prompt);
        if (s.empty())
            std::cout << "Ошибка ввода! Значение не может быть пустым. Повторите ввод\n";
    } while (s.empty());
    return s;
}

// Считать целое число в диапазоне [min; max] с проверкой корректности
int ReadInt(const std::string& prompt, int min, int max)
{
    while (true)
    {
        std::string s = ReadLine(prompt);
        try
        {
            size_t pos = 0;
            int value = std::stoi(s, &pos);
            if (pos == s.size() && value >= min && value <= max)
                return value;
        }
        catch (...) {} // stoi бросает исключение, если введено не число
        std::cout << "Ошибка ввода! Введите целое число от " << min << " до " << max
            << ". Повторите ввод\n";
    }
}

// Считать дробное число не меньше min (можно вводить через точку или запятую)
double ReadDouble(const std::string& prompt, double min)
{
    while (true)
    {
        std::string s = ReadLine(prompt);
        for (char& c : s)
            if (c == ',') c = '.';
        try
        {
            size_t pos = 0;
            double value = std::stod(s, &pos);
            if (pos == s.size() && value >= min)
                return value;
        }
        catch (...) {}
        std::cout << "Ошибка ввода! Введите число не меньше " << min << ". Повторите ввод\n";
    }
}

void Pause()
{
    ReadLine("\nНажмите \"Ввод\" для продолжения...");
}

void ClearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    std::cout << "\n\n";
#endif
}

// ===================== Главная программа =====================
int main()
{
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
#endif

    // Объекты предметной области
    Customer customer;                         // Заказчик
    TechnicalSpecification tz("", &customer);  // Техническое задание
    std::vector<Developer*> staff;             // Список разработчиков
    std::unique_ptr<Manager> manager;          // Менеджер
    std::unique_ptr<Project> project;          // Проект (появляется после оформления)
    std::unique_ptr<Invoice> invoice;          // Счет (появляется после выставления)
    int invoiceCounter = 0;                    // номер следующего счета

    int selectItem = -1;
    while (selectItem != 0)
    {
        ClearScreen();
        std::cout << "=== Приложение \"Команда разработчиков\" ===\n\n";
        std::cout << "Выберите действие:\n";
        std::cout << " 1 - Ввести данные заказчика\n";
        std::cout << " 2 - Создать новое техническое задание\n";
        std::cout << " 3 - Добавить работу в ТЗ\n";
        std::cout << " 4 - Удалить работу из ТЗ\n";
        std::cout << " 5 - Показать ТЗ\n";
        std::cout << " 6 - Добавить разработчика\n";
        std::cout << " 7 - Показать список разработчиков\n";
        std::cout << " 8 - Оформить проект (менеджер назначает разработчиков)\n";
        std::cout << " 9 - Отметить часы разработчика\n";
        std::cout << "10 - Показать проект\n";
        std::cout << "11 - Выставить счет заказчику\n";
        std::cout << "12 - Оплатить счет\n";
        std::cout << "13 - Заполнить тестовыми данными\n";
        std::cout << " 0 - Выход\n";
        selectItem = ReadInt("> ", 0, 13);
        ClearScreen();

        try
        {
            switch (selectItem)
            {
            case 1: // ---------- Заказчик ----------
            {
                std::cout << "Ввод данных заказчика\n";
                customer.SetLastName(ReadNotEmpty("Фамилия: "));
                customer.SetFirstName(ReadNotEmpty("Имя: "));
                customer.SetMiddleName(ReadLine("Отчество: "));
                customer.SetCompany(ReadLine("Организация: "));
                customer.SetPhone(ReadLine("Телефон: "));
                std::cout << "\nЗаказчик сохранен: " << customer.About() << "\n";
                break;
            }
            case 2: // ---------- Новое ТЗ ----------
            {
                std::string title = ReadNotEmpty("Введите название ТЗ: ");
                if (project) project->Close(); // старый проект больше не нужен
                project.reset();
                invoice.reset();
                tz = TechnicalSpecification(title, &customer);
                std::cout << "Создано новое ТЗ \"" << title << "\" (перечень работ пуст)\n";
                break;
            }
            case 3: // ---------- Добавить работу ----------
            {
                std::cout << "Добавление работы в ТЗ\n";
                std::string name = ReadNotEmpty("Название работы: ");
                std::string qual = ReadNotEmpty("Требуемая квалификация (например, C++ Middle): ");
                int count = ReadInt("Количество специалистов: ", 1, 100);
                double hours = ReadDouble("Плановое количество часов: ", 0);
                tz.AddWork(Work(name, qual, count, hours));
                std::cout << "Работа добавлена. Всего работ в ТЗ: " << tz.GetCount() << "\n";
                break;
            }
            case 4: // ---------- Удалить работу ----------
            {
                if (tz.GetCount() == 0)
                {
                    std::cout << "Перечень работ пуст - удалять нечего\n";
                    break;
                }
                tz.Print();
                int item = ReadInt("Введите номер удаляемой работы: ", 1, tz.GetCount());
                tz.EraseWork(item);
                std::cout << "Работа №" << item << " удалена\n";
                break;
            }
            case 5: // ---------- Показать ТЗ ----------
                tz.Print();
                break;

            case 6: // ---------- Добавить разработчика ----------
            {
                std::cout << "Добавление разработчика\n";
                std::string last = ReadNotEmpty("Фамилия: ");
                std::string first = ReadNotEmpty("Имя: ");
                std::string middle = ReadLine("Отчество: ");
                std::string qual = ReadNotEmpty("Квалификация (например, C++ Middle): ");
                double rate = ReadDouble("Ставка, руб/ч: ", 0);
                staff.push_back(new Developer(last, first, middle, qual, rate));
                std::cout << "Разработчик добавлен. Всего разработчиков: " << staff.size() << "\n";
                break;
            }
            case 7: // ---------- Список разработчиков ----------
            {
                if (staff.empty())
                {
                    std::cout << "Список разработчиков пуст!\n";
                    break;
                }
                std::cout << "Список разработчиков:\n";
                for (size_t i = 0; i < staff.size(); i++)
                    std::cout << i + 1 << " | " << staff[i]->About()
                    << " | отработано: " << staff[i]->GetTotalHours() << " ч\n";
                break;
            }
            case 8: // ---------- Оформить проект ----------
            {
                if (tz.GetTitle().empty() || tz.GetCount() == 0)
                {
                    std::cout << "Сначала создайте ТЗ и добавьте в него работы (пункты 2 и 3)\n";
                    break;
                }
                if (staff.empty())
                {
                    std::cout << "Сначала добавьте разработчиков (пункт 6)\n";
                    break;
                }
                if (!manager)
                {
                    std::cout << "Введите данные менеджера\n";
                    std::string last = ReadNotEmpty("Фамилия: ");
                    std::string first = ReadNotEmpty("Имя: ");
                    std::string middle = ReadLine("Отчество: ");
                    manager = std::make_unique<Manager>(last, first, middle);
                }
                std::string name = ReadNotEmpty("Название проекта: ");
                if (project) project->Close(); // освободить разработчиков старого проекта
                invoice.reset();
                project = std::make_unique<Project>(manager->CreateProject(name, tz, staff));
                std::cout << "\nМенеджер " << manager->GetFIO() << " оформил проект.\n";
                project->Print();
                if (!project->IsFullyStaffed())
                    std::cout << "Внимание: не хватает свободных разработчиков нужной квалификации!\n";
                break;
            }
            case 9: // ---------- Отметить часы ----------
            {
                if (!project)
                {
                    std::cout << "Проект еще не оформлен (пункт 8)\n";
                    break;
                }
                for (size_t i = 0; i < staff.size(); i++)
                    std::cout << i + 1 << " | " << staff[i]->GetFIO() << "\n";
                int num = ReadInt("Выберите номер разработчика: ", 1, (int)staff.size());
                double hours = ReadDouble("Сколько часов отработано: ", 0.1);
                if (staff[num - 1]->LogHours(*project, hours))
                    std::cout << "Часы учтены\n";
                else
                    std::cout << "Ошибка: этот разработчик не назначен на проект!\n";
                break;
            }
            case 10: // ---------- Показать проект ----------
                if (project) project->Print();
                else std::cout << "Проект еще не оформлен (пункт 8)\n";
                break;

            case 11: // ---------- Выставить счет ----------
            {
                if (!project)
                {
                    std::cout << "Проект еще не оформлен (пункт 8)\n";
                    break;
                }
                std::string date = ReadNotEmpty("Дата счета (например, 30.11.2026): ");
                invoice = std::make_unique<Invoice>(
                    manager->IssueInvoice(*project, ++invoiceCounter, date));
                std::cout << "Стоимость проекта рассчитана, заказчику выставлен счет:\n";
                invoice->Print();
                break;
            }
            case 12: // ---------- Оплатить счет ----------
            {
                if (!invoice)
                {
                    std::cout << "Счет еще не выставлен (пункт 11)\n";
                    break;
                }
                if (invoice->IsPaid())
                {
                    std::cout << "Счет уже оплачен\n";
                    break;
                }
                invoice->Pay();
                std::cout << "Счет оплачен:\n";
                invoice->Print();
                break;
            }
            case 13: // ---------- Тестовые данные ----------
            {
                customer = Customer("Петров", "Иван", "Сергеевич", "ООО \"Альфа\"", "+375291234567");
                if (project) project->Close();
                project.reset();
                invoice.reset();
                tz = TechnicalSpecification("Учетная система склада", &customer);
                tz.AddWork(Work("Разработка серверной части", "C++ Middle", 2, 120));
                tz.AddWork(Work("Тестирование", "QA Junior", 1, 60));
                for (Developer* d : staff) delete d;
                staff = {
                    new Developer("Иванов", "Алексей", "Петрович", "C++ Middle", 25),
                    new Developer("Козлов", "Дмитрий", "Олегович", "C++ Middle", 27),
                    new Developer("Морозова", "Елена", "Игоревна", "QA Junior", 12),
                    new Developer("Новиков", "Павел", "Андреевич", "C++ Senior", 40)
                };
                manager = std::make_unique<Manager>("Сидорова", "Анна", "Викторовна");
                std::cout << "Тестовые данные загружены: заказчик, ТЗ с 2 работами, "
                    "4 разработчика, менеджер\n";
                break;
            }
            case 0:
                std::cout << "Работа программы завершена\n";
                break;
            }
        }
        catch (const std::exception& e) // обработка исключительных ситуаций
        {
            std::cout << "Ошибка: " << e.what() << "\n";
        }

        if (selectItem != 0)
            Pause();
    }

    for (Developer* d : staff)  // освобождение памяти
        delete d;
    return 0;
}
