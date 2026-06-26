/*
    Варіант — Нотатник із тегами

    Програма дозволяє:
    - створювати нотатки;
    - додавати теги;
    - переглядати всі нотатки;
    - шукати за текстом;
    - шукати за тегом;
    - видаляти нотатки;
    - зберігати дані у файл.
*/

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

struct Note {
    std::string text;
    std::string tag;
};

// Видаляє зайві пробіли
std::string trim(const std::string& s) {

    const std::string ws = " \t\r\n";

    size_t start = s.find_first_not_of(ws);

    if (start == std::string::npos)
        return "";

    size_t end = s.find_last_not_of(ws);

    return s.substr(start, end - start + 1);
}

// Розбиває рядок на частини
std::vector<std::string> split(
    const std::string& line,
    char delimiter) {

    std::vector<std::string> parts;

    std::stringstream ss(line);

    std::string item;

    while (getline(ss, item, delimiter)) {
        parts.push_back(trim(item));
    }

    return parts;
}

// Завантаження нотаток із файлу
std::vector<Note> loadNotes(
    const std::string& filename) {

    std::vector<Note> notes;

    std::ifstream file(filename);

    if (!file.is_open())
        return notes;

    std::string line;

    while (getline(file, line)) {

        auto parts = split(line, '|');

        if (parts.size() != 2)
            continue;

        Note n;

        n.text = parts[0];
        n.tag = parts[1];

        notes.push_back(n);
    }

    return notes;
}

// Збереження нотаток у файл
void saveNotes(
    const std::string& filename,
    const std::vector<Note>& notes) {

    std::ofstream file(filename);

    for (const auto& n : notes) {

        file << n.text
             << "|"
             << n.tag
             << "\n";
    }
}

// Зчитування непорожнього рядка
std::string readString(
    const std::string& prompt) {

    while (true) {

        std::cout << prompt;

        std::string value;

        getline(std::cin, value);

        value = trim(value);

        if (!value.empty())
            return value;

        std::cout
            << "Поле не може бути порожнім.\n";
    }
}

// Виведення однієї нотатки
void printNote(
    int index,
    const Note& n) {

    std::cout << index
              << ". "
              << n.text
              << " | Тег: "
              << n.tag
              << "\n";
}

// Додавання нової нотатки
void addNote(
    std::vector<Note>& notes) {

    std::cout
        << "\n--- Додавання нотатки ---\n";

    Note n;

    n.text = readString("Текст: ");
    n.tag = readString("Тег: ");

    notes.push_back(n);

    std::cout
        << "Нотатку додано.\n";
}

// Показ усіх нотаток
void showNotes(
    const std::vector<Note>& notes) {

    std::cout
        << "\n--- Усі нотатки ---\n";

    if (notes.empty()) {

        std::cout
            << "Нотаток немає.\n";

        return;
    }

    for (size_t i = 0;
         i < notes.size();
         i++) {

        printNote(i + 1, notes[i]);
    }
}

// Пошук за текстом
void searchText(
    const std::vector<Note>& notes) {

    std::string text =
        readString("Введіть текст: ");

    bool found = false;

    for (size_t i = 0;
         i < notes.size();
         i++) {

        if (notes[i].text.find(text)
            != std::string::npos) {

            printNote(i + 1, notes[i]);

            found = true;
        }
    }

    if (!found)
        std::cout
            << "Нічого не знайдено.\n";
}

// Пошук за тегом
void searchTag(
    const std::vector<Note>& notes) {

    std::string tag =
        readString("Введіть тег: ");

    bool found = false;

    for (size_t i = 0;
         i < notes.size();
         i++) {

        if (notes[i].tag.find(tag)
            != std::string::npos) {

            printNote(i + 1, notes[i]);

            found = true;
        }
    }

    if (!found)
        std::cout
            << "Нічого не знайдено.\n";
}

// Зчитування номера меню
int readNumber(int min, int max) {

    while (true) {

        std::string line;

        getline(std::cin, line);

        std::stringstream ss(line);

        int number;

        if (ss >> number &&
            ss.eof() &&
            number >= min &&
            number <= max) {

            return number;
        }

        std::cout
            << "Невірний ввід. Повторіть: ";
    }
}

// Видалення нотатки
void deleteNote(
    std::vector<Note>& notes) {

    if (notes.empty()) {

        std::cout
            << "Нотаток немає.\n";

        return;
    }

    showNotes(notes);

    std::cout
        << "\nНомер нотатки: ";

    int index =
        readNumber(
            1,
            static_cast<int>(notes.size())) - 1;

    notes.erase(
        notes.begin() + index);

    std::cout
        << "Нотатку видалено.\n";
}

// Виведення меню
void showMenu() {

    std::cout
        << "\n-----Нотатник із тегами-----\n";

    std::cout
        << "1. Додати нотатку\n";

    std::cout
        << "2. Показати всі\n";

    std::cout
        << "3. Пошук за текстом\n";

    std::cout
        << "4. Пошук за тегом\n";

    std::cout
        << "5. Видалити нотатку\n";

    std::cout
        << "0. Зберегти і вийти\n";
}

// Головна функція програми
int main() {

    const std::string filename =
        "notes.txt";

    auto notes =
        loadNotes(filename);

    while (true) {

        showMenu();

        std::cout
            << "Ваш вибір: ";

        int choice =
            readNumber(0, 5);

        switch (choice) {

            case 1:
                addNote(notes);
                break;

            case 2:
                showNotes(notes);
                break;

            case 3:
                searchText(notes);
                break;

            case 4:
                searchTag(notes);
                break;

            case 5:
                deleteNote(notes);
                break;

            case 0:

                saveNotes(
                    filename,
                    notes);

                std::cout
                    << "Дані збережено.\n";

                return 0;
        }
    }

    return 0;
}