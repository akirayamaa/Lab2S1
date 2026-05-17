#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <cctype>
#include <chrono>
#include <thread>

using namespace std;

int readInt(string text, int minValue, int maxValue) {
    int number;

    while (true) {
        cout << text;
        cin >> number;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Ошибка. Нужно ввести число.\n";
        } else if (number < minValue || number > maxValue) {
            cout << "Ошибка. Число должно быть от " << minValue << " до " << maxValue << ".\n";
        } else {
            cin.ignore(10000, '\n');
            return number;
        }
    }
}

double readDouble(string text, double minValue, double maxValue) {
    double number;

    while (true) {
        cout << text;
        cin >> number;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Ошибка. Нужно ввести число.\n";
        } else if (number < minValue || number > maxValue) {
            cout << "Ошибка. Число должно быть от " << minValue << " до " << maxValue << ".\n";
        } else {
            cin.ignore(10000, '\n');
            return number;
        }
    }
}

char readAnswer(string text) {
    char answer;

    while (true) {
        cout << text << " (y/n): ";
        cin >> answer;
        cin.ignore(10000, '\n');

        answer = tolower(answer);

        if (answer == 'y' || answer == 'n') {
            return answer;
        }

        cout << "Введите y или n.\n";
    }
}

void passwordGenerator();
void numberConverter();
void atmSimulator();
void rockPaperScissors();
void textAnalyzer();
void timerTask();

void repeatMenu(void (*task)()) {
    cout << "\nЗадача завершена.\n";
    cout << "1. Выполнить задачу еще раз\n";
    cout << "2. Вернуться в главное меню\n";

    int choice = readInt("Выберите действие: ", 1, 2);

    if (choice == 1) {
        task();
    }
}

void passwordGenerator() {
    cout << "\n=== Задача 1. Генератор случайных паролей ===\n";

    int length = readInt("Введите длину пароля от 6 до 32: ", 6, 32);

    char digitsAnswer = readAnswer("Использовать цифры");
    char bigLettersAnswer = readAnswer("Использовать прописные буквы");
    char smallLettersAnswer = readAnswer("Использовать строчные буквы");
    char specialAnswer = readAnswer("Использовать спецсимволы");

    string symbols = "";

    if (digitsAnswer == 'y') {
        symbols += "0123456789";
    }

    if (bigLettersAnswer == 'y') {
        symbols += "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    }

    if (smallLettersAnswer == 'y') {
        symbols += "abcdefghijklmnopqrstuvwxyz";
    }

    if (specialAnswer == 'y') {
        symbols += "!@#$%^&*";
    }

    if (symbols == "") {
        cout << "Вы не выбрали ни один тип символов. Будут использованы строчные буквы.\n";
        symbols = "abcdefghijklmnopqrstuvwxyz";
        smallLettersAnswer = 'y';
    }

    char again = 'y';

    while (again == 'y') {
        string password = "";

        for (int i = 0; i < length; i++) {
            int index = rand() % symbols.length();
            password += symbols[index];
        }

        cout << "\nВаш пароль: " << password << "\n";

        int typeCount = 0;

        if (digitsAnswer == 'y') {
            typeCount++;
        }

        if (bigLettersAnswer == 'y') {
            typeCount++;
        }

        if (smallLettersAnswer == 'y') {
            typeCount++;
        }

        if (specialAnswer == 'y') {
            typeCount++;
        }

        if (length < 10 || typeCount == 1) {
            cout << "Надежность пароля: слабый\n";
        } else if (length < 16 || typeCount < 4) {
            cout << "Надежность пароля: средний\n";
        } else {
            cout << "Надежность пароля: сильный\n";
        }

        again = readAnswer("Сгенерировать еще один пароль");
    }

    repeatMenu(passwordGenerator);
}

int symbolToNumber(char symbol) {
    symbol = toupper(symbol);

    if (symbol >= '0' && symbol <= '9') {
        return symbol - '0';
    }

    if (symbol >= 'A' && symbol <= 'F') {
        return symbol - 'A' + 10;
    }

    return -1;
}

char numberToSymbol(int number) {
    if (number >= 0 && number <= 9) {
        return '0' + number;
    }

    return 'A' + number - 10;
}

bool isCorrectNumber(string number, int base) {
    for (int i = 0; i < number.length(); i++) {
        int digit = symbolToNumber(number[i]);

        if (digit < 0 || digit >= base) {
            return false;
        }
    }

    return true;
}

long long toDecimal(string number, int base) {
    long long result = 0;

    for (int i = 0; i < number.length(); i++) {
        int digit = symbolToNumber(number[i]);
        result = result * base + digit;
    }

    return result;
}

string fromDecimal(long long number, int base) {
    if (number == 0) {
        return "0";
    }

    string result = "";

    while (number > 0) {
        int digit = number % base;
        result += numberToSymbol(digit);
        number = number / base;
    }

    reverse(result.begin(), result.end());

    return result;
}

void numberConverter() {
    cout << "\n=== Задача 2. Конвертер систем счисления ===\n";

    int fromBase = readInt("Введите исходную систему счисления от 2 до 16: ", 2, 16);
    int toBase = readInt("Введите целевую систему счисления от 2 до 16: ", 2, 16);

    string number;

    cout << "Введите число: ";
    cin >> number;
    cin.ignore(10000, '\n');

    if (!isCorrectNumber(number, fromBase)) {
        cout << "Ошибка. Число не подходит для выбранной системы счисления.\n";
        repeatMenu(numberConverter);
        return;
    }

    long long decimalNumber = toDecimal(number, fromBase);
    string result = fromDecimal(decimalNumber, toBase);

    cout << "Число " << number << " в системе " << fromBase
         << " = " << result << " в системе " << toBase << "\n";

    repeatMenu(numberConverter);
}

void atmSimulator() {
    cout << "\n=== Задача 3. Симулятор банкомата ===\n";

    double balance = 10000;
    int operations = 0;
    bool work = true;

    while (work && operations < 10) {
        cout << "\nМеню банкомата:\n";
        cout << "1. Проверить баланс\n";
        cout << "2. Снять наличные\n";
        cout << "3. Пополнить счет\n";
        cout << "0. Выход\n";

        int choice = readInt("Выберите операцию: ", 0, 3);

        if (choice == 0) {
            work = false;
        } else if (choice == 1) {
            operations++;
            cout << "Ваш баланс: " << balance << " руб.\n";
        } else if (choice == 2) {
            operations++;

            double money = readDouble("Введите сумму снятия: ", 1, 5000);

            if (money > balance) {
                cout << "Недостаточно средств.\n";
            } else {
                balance -= money;
                cout << "Вы сняли " << money << " руб.\n";
            }

            cout << "Баланс: " << balance << " руб.\n";
        } else if (choice == 3) {
            operations++;

            double money = readDouble("Введите сумму пополнения: ", 1, 1000000);

            balance += money;

            cout << "Счет попнен на " << money << " руб.\n";
            cout << "Баланс: " << balance << " руб.\n";
        }

        if (choice != 0) {
            cout << "Операций выполнено: " << operations << " из 10\n";
        }
    }

    if (operations == 10) {
        cout << "Лимит операций за сеанс достигнут.\n";
    }

    repeatMenu(atmSimulator);
}

string moveName(int move) {
    if (move == 1) {
        return "камень";
    }

    if (move == 2) {
        return "ножницы";
    }

    return "бумага";
}

int computerMove(int userMove, int difficulty) {
    if (difficulty == 1) {
        return rand() % 3 + 1;
    }

    if (difficulty == 2) {
        int chance = rand() % 100 + 1;

        if (chance <= 70) {
            return rand() % 3 + 1;
        }
    }

    if (userMove == 1) {
        return 3;
    }

    if (userMove == 2) {
        return 1;
    }

    return 2;
}

void rockPaperScissors() {
    cout << "\n=== Задача 4. Камень, ножницы, бумага ===\n";

    cout << "Выберите сложность:\n";
    cout << "1. Легкий\n";
    cout << "2. Средний\n";
    cout << "3. Сложный\n";

    int difficulty = readInt("Ваш выбор: ", 1, 3);

    int wins = 0;
    int losses = 0;
    int draws = 0;

    char again = 'y';

    while (again == 'y') {
        cout << "\n1. Камень\n";
        cout << "2. Ножницы\n";
        cout << "3. Бумага\n";

        int userMove = readInt("Ваш выбор: ", 1, 3);
        int compMove = computerMove(userMove, difficulty);

        cout << "Вы выбрали: " << moveName(userMove) << "\n";
        cout << "Компьютер выбрал: " << moveName(compMove) << "\n";

        if (userMove == compMove) {
            cout << "Ничья.\n";
            draws++;
        } else if (
            (userMove == 1 && compMove == 2) ||
            (userMove == 2 && compMove == 3) ||
            (userMove == 3 && compMove == 1)
        ) {
            cout << "Вы победили.\n";
            wins++;
        } else {
            cout << "Вы проиграли.\n";
            losses++;
        }

        cout << "Счет: победы - " << wins
             << ", поражения - " << losses
             << ", ничьи - " << draws << "\n";

        again = readAnswer("Сыграть еще раз");
    }

    cout << "\nИтоговая статистика:\n";
    cout << "Победы: " << wins << "\n";
    cout << "Поражения: " << losses << "\n";
    cout << "Ничьи: " << draws << "\n";

    repeatMenu(rockPaperScissors);
}

void textAnalyzer() {
    cout << "\n=== Задача 5. Анализатор текста ===\n";

    string text;

    cout << "Введите текст до 1000 символов:\n";
    getline(cin, text);

    while (text.length() > 1000) {
        cout << "Слишком длинный текст. Введите заново:\n";
        getline(cin, text);
    }

    int symbolsWithSpaces = text.length();
    int symbolsWithoutSpaces = 0;
    int words = 0;
    int sentences = 0;

    string currentWord = "";
    string longestWord = "";
    string shortestWord = "";

    int letters[26];

    for (int i = 0; i < 26; i++) {
        letters[i] = 0;
    }

    string palindromeText = "";

    for (int i = 0; i < text.length(); i++) {
        char symbol = text[i];

        if (symbol != ' ') {
            symbolsWithoutSpaces++;
        }

        if (symbol == '.' || symbol == '!' || symbol == '?') {
            sentences++;
        }

        if (isalpha(symbol)) {
            char smallSymbol = tolower(symbol);

            if (smallSymbol >= 'a' && smallSymbol <= 'z') {
                letters[smallSymbol - 'a']++;
            }
        }

        if (isalnum(symbol)) {
            palindromeText += tolower(symbol);
        }

        if (isalnum(symbol)) {
            currentWord += symbol;
        } else {
            if (currentWord != "") {
                words++;

                if (longestWord == "" || currentWord.length() > longestWord.length()) {
                    longestWord = currentWord;
                }

                if (shortestWord == "" || currentWord.length() < shortestWord.length()) {
                    shortestWord = currentWord;
                }

                currentWord = "";
            }
        }
    }

    if (currentWord != "") {
        words++;

        if (longestWord == "" || currentWord.length() > longestWord.length()) {
            longestWord = currentWord;
        }

        if (shortestWord == "" || currentWord.length() < shortestWord.length()) {
            shortestWord = currentWord;
        }
    }

    string reversedText = palindromeText;
    reverse(reversedText.begin(), reversedText.end());

    cout << "\nСтатистика текста:\n";
    cout << "Символов с пробелами: " << symbolsWithSpaces << "\n";
    cout << "Символов без пробелов: " << symbolsWithoutSpaces << "\n";
    cout << "Слов: " << words << "\n";
    cout << "Предложений: " << sentences << "\n";

    if (words > 0) {
        cout << "Самое длинное слово: " << longestWord << "\n";
        cout << "Самое короткое слово: " << shortestWord << "\n";
    } else {
        cout << "Слова не найдены.\n";
    }

    cout << "\nЧастота букв английского алфавита:\n";

    for (int i = 0; i < 26; i++) {
        if (letters[i] > 0) {
            cout << char('a' + i) << ": " << letters[i] << "\n";
        }
    }

    if (palindromeText != "" && palindromeText == reversedText) {
        cout << "\nТекст является палиндромом.\n";
    } else {
        cout << "\nТекст не является палиндромом.\n";
    }

    repeatMenu(textAnalyzer);
}

void simpleTimer(int seconds) {
    int startSeconds = seconds;

    bool showed50 = false;
    bool showed25 = false;
    bool showed10 = false;

    cout << "\nТаймер запущен.\n";

    while (seconds > 0) {
        cout << "Осталось секунд: " << seconds << "\n";

        int percent = seconds * 100 / startSeconds;

        if (percent <= 50 && !showed50) {
            cout << "Уведомление: осталось 50% времени.\n";
            showed50 = true;
        }

        if (percent <= 25 && !showed25) {
            cout << "Уведомление: осталось 25% времени.\n";
            showed25 = true;
        }

        if (percent <= 10 && !showed10) {
            cout << "Уведомление: осталось 10% времени.\n";
            showed10 = true;
        }

        this_thread::sleep_for(chrono::seconds(1));

        seconds--;
    }

    cout << "\n*** Время вышло! ***\n";
    cout << "!!! Звуковое уведомление: BEEP BEEP BEEP !!!\n";
}

void timerTask() {
    cout << "\n=== Задача 6. Таймер обратного отсчета ===\n";

    cout << "1. Обычный таймер\n";
    cout << "2. Интервальный таймер\n";

    int mode = readInt("Выберите режим: ", 1, 2);

    if (mode == 1) {
        int seconds = readInt("Введите время от 10 до 3600 секунд: ", 10, 3600);
        simpleTimer(seconds);
    } else {
        int seconds = readInt("Введите длину одного интервала от 10 до 3600 секунд: ", 10, 3600);
        int count = readInt("Введите количество интервалов от 2 до 10: ", 2, 10);

        for (int i = 1; i <= count; i++) {
            cout << "\nИнтервал " << i << " из " << count << "\n";
            simpleTimer(seconds);
        }
    }

    repeatMenu(timerTask);
}

void showMenu() {
    cout << "\n=== ЛАБОРАТОРНАЯ РАБОТА 1 ===\n";
    cout << "Задача 1. Генератор случайных паролей\n";
    cout << "Задача 2. Конвертер систем счисления\n";
    cout << "Задача 3. Симулятор банкомата\n";
    cout << "Задача 4. Игра \"Камень, ножницы, бумага\"\n";
    cout << "Задача 5. Анализатор текста\n";
    cout << "Задача 6. Таймер обратного отсчета с уведомлениями\n";
    cout << "0. Выход\n";
}

int main() {
    srand(time(0));

    bool isRunning = true;

    while (isRunning) {
        showMenu();

        int choice = readInt("\nВыберите задачу: ", 0, 6);

        switch (choice) {
            case 1:
                passwordGenerator();
                break;

            case 2:
                numberConverter();
                break;

            case 3:
                atmSimulator();
                break;

            case 4:
                rockPaperScissors();
                break;

            case 5:
                textAnalyzer();
                break;

            case 6:
                timerTask();
                break;

            case 0:
                cout << "Выход из программы.\n";
                isRunning = false;
                break;
        }
    }

    return 0;
}
