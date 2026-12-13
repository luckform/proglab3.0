#include <cstddef>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

#include "substring_search.h"
#include "text_utils.h"
#include "timing.h"
#include "word_tasks.h"

#ifdef _WIN32
#include <windows.h>
#endif

namespace {

using Words = tasks::Words;

text::Sequence seq;
bool loaded = false;

void setupConsole() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
}

std::string padRight(const std::string& s, std::size_t width) {
    std::size_t chars = 0;
    for (std::size_t i = 0; i < s.size(); ++i)
        if ((static_cast<unsigned char>(s[i]) & 0xC0) != 0x80) ++chars;
    return s + std::string(chars < width ? width - chars : 0, ' ');
}

std::string padLeft(const std::string& s, std::size_t width) {
    std::size_t chars = 0;
    for (std::size_t i = 0; i < s.size(); ++i)
        if ((static_cast<unsigned char>(s[i]) & 0xC0) != 0x80) ++chars;
    return std::string(chars < width ? width - chars : 0, ' ') + s;
}

bool readLine(const std::string& prompt, std::string& out) {
    std::cout << prompt;
    return static_cast<bool>(std::getline(std::cin, out));
}

bool readInt(const std::string& prompt, int& out) {
    std::string line;
    if (!readLine(prompt, line)) return false;
    if (!text::parseInt(line, out)) {
        std::cout << "Ошибка ввода, нужно целое число.\n";
        return false;
    }
    return true;
}

bool readFile(const std::string& path, std::string& out) {
    std::ifstream f(path.c_str());
    if (!f) return false;
    char c;
    while (f.get(c)) out += c;
    return true;
}

bool requireLoaded() {
    if (!loaded) std::cout << "Сначала введите последовательность (пункт 1).\n";
    return loaded;
}

void showWords(const std::string& title, const Words& w) {
    std::cout << title << "\n";
    if (w.empty()) std::cout << "  (таких слов нет)\n";
    else std::cout << "  " << text::join(w, " ") << "\n";
}

void showSequence() {
    std::cout << "Исходные слова:          " << text::join(seq.original, " ") << "\n";
    std::cout << "Отредактированный текст: " << seq.cleaned << "\n";
}

void loadRaw(const std::string& input) {
    const std::string raw = text::normalizeEllipsis(input);
    std::string error;
    if (!text::validate(raw, error)) {
        std::cout << "Ошибка: " << error << ".\n";
        return;
    }
    seq = text::parse(raw);
    loaded = true;
    std::cout << "Принято слов: " << seq.original.size() << "\n";
    showSequence();
}

void inputSequence() {
    int mode = 0;
    if (!readInt("Ввод: 1 - с клавиатуры, 2 - из файла: ", mode)) return;
    std::string raw;
    if (mode == 1) {
        if (!readLine("Введите от 1 до 50 слов (по 1-10 символов), в конце точка:\n", raw)) return;
    } else if (mode == 2) {
        std::string path;
        if (!readLine("Путь к файлу: ", path)) return;
        if (!readFile(path, raw)) {
            std::cout << "Ошибка: не удалось открыть файл.\n";
            return;
        }
    } else {
        std::cout << "Ошибка. Нужно ввести 1 или 2.\n";
        return;
    }
    loadRaw(raw);
}

void selectionTask(int id) {
    const Words& w = seq.edited;
    switch (id) {
        case 1: showWords("Слова в обратном порядке:", tasks::reversed(w)); break;
        case 2: showWords("Слова в алфавитном порядке:", tasks::sortedAlphabetically(w)); break;
        case 3: showWords("Слова без цифр:", tasks::withoutDigits(w)); break;
        case 4: showWords("Слова с одинаковыми буквами:", tasks::withRepeatedLetters(w)); break;
        case 5: showWords("Слова, где первая буква встречается ещё раз:", tasks::withRepeatedFirstLetter(w)); break;
        case 6: showWords("Сначала только буквы, затем только цифры, затем буквы и цифры:",
                          tasks::lettersThenDigitsThenMixed(w)); break;
    }
}

void transformTask(int id, const std::string& removeSet) {
    const Words& w = seq.original;
    switch (id) {
        case 1: showWords("Первая буква прописная:", tasks::capitalizeFirst(w)); break;
        case 2: {
            std::cout << "Количество символов в словах:\n";
            const std::vector<int> len = tasks::lengths(w);
            for (std::size_t i = 0; i < w.size(); ++i) std::cout << "  " << w[i] << " - " << len[i] << "\n";
            break;
        }
        case 3: showWords("После удаления символов \"" + removeSet + "\":", tasks::removeChars(w, removeSet)); break;
        case 4: showWords("Цифры заменены на буквы (1 - a, 2 - b, ...):", tasks::digitsToLetters(w)); break;
        case 5: showWords("Цифры перемещены в конец слов:", tasks::digitsToEnd(w)); break;
        case 6: std::cout << "Слова вертикально:\n" << tasks::vertical(w); break;
        case 7: std::cout << "Слова в колонках:\n" << tasks::columns(w); break;
    }
}

void removeCharsTask() {
    std::string set;
    if (!readLine("Какие буквы и цифры удалить: ", set)) return;
    transformTask(3, set);
}

void printPositions(const std::string& name, const search::Positions& p, double us) {
    std::cout << padRight(name, 12) << std::setw(10) << us << " мкс   ";
    if (p.empty()) std::cout << "не найдено";
    else
        for (std::size_t i = 0; i < p.size(); ++i) std::cout << (i ? " " : "") << p[i];
    std::cout << "\n";
}

void searchTask(const std::string& pattern) {
    const std::string& t = seq.cleaned;
    const int reps = 1000;
    search::Positions a, b, c;
    const double ta = timing::averageUs([&] { a = search::naive(t, pattern); timing::sink(static_cast<long long>(a.size())); }, reps);
    const double tb = timing::averageUs([&] { b = search::kmp(t, pattern); timing::sink(static_cast<long long>(b.size())); }, reps);
    const double tc = timing::averageUs([&] { c = search::boyerMoore(t, pattern); timing::sink(static_cast<long long>(c.size())); }, reps);
    std::cout << "Текст: " << t << "\n";
    std::cout << "Позиции вхождений (с нуля), среднее время за " << reps << " запусков:\n";
    printPositions("Линейный", a, ta);
    printPositions("КМП", b, tb);
    printPositions("Бойер-Мур", c, tc);
    std::cout << "Результаты " << ((a == b && b == c) ? "совпадают" : "НЕ СОВПАДАЮТ") << "\n";
}

void searchInput() {
    std::string pattern;
    if (!readLine("Подстрока для поиска: ", pattern)) return;
    if (pattern.empty()) {
        std::cout << "Ошибка: подстрока пустая.\n";
        return;
    }
    searchTask(pattern);
}

std::string randomText(std::mt19937& gen, int len, int alphabet) {
    std::string s;
    for (int i = 0; i < len; ++i) s += static_cast<char>('a' + static_cast<int>(gen() % static_cast<unsigned>(alphabet)));
    return s;
}

void benchmarkRow(const std::string& label, const std::string& text, const std::string& pattern, int reps) {
    search::Positions a, b, c;
    const double ta = timing::averageUs([&] { a = search::naive(text, pattern); timing::sink(static_cast<long long>(a.size())); }, reps);
    const double tb = timing::averageUs([&] { b = search::kmp(text, pattern); timing::sink(static_cast<long long>(b.size())); }, reps);
    const double tc = timing::averageUs([&] { c = search::boyerMoore(text, pattern); timing::sink(static_cast<long long>(c.size())); }, reps);
    const char* best = "линейный";
    double bestT = ta;
    if (tb < bestT) { bestT = tb; best = "КМП"; }
    if (tc < bestT) { bestT = tc; best = "Бойер-Мур"; }
    std::cout << padRight(label, 14) << std::setw(8) << pattern.size() << std::setw(9) << a.size()
              << std::setw(13) << ta << std::setw(13) << tb << std::setw(13) << tc
              << "   " << padRight(best, 11) << ((a == b && b == c) ? "да" : "НЕТ") << "\n";
}

void benchmark() {
    std::mt19937 gen(12345);
    const int textLens[] = {1000, 10000, 100000, 1000000};
    const int patLens[] = {3, 10, 50};
    std::cout << "Время в мкс (среднее по повторам), алфавит из 4 букв\n";
    std::cout << padRight("Длина текста", 14) << padLeft("Образец", 8) << padLeft("Совп.", 9)
              << padLeft("Линейный", 13) << padLeft("КМП", 13) << padLeft("Бойер-Мур", 13)
              << "   " << padRight("Быстрее", 11) << "Верно\n";
    for (int tl : textLens) {
        const std::string text = randomText(gen, tl, 4);
        const int reps = tl >= 1000000 ? 5 : tl >= 100000 ? 20 : tl >= 10000 ? 100 : 1000;
        for (int pl : patLens) {
            const int start = static_cast<int>(gen() % static_cast<unsigned>(tl - pl));
            std::string pattern;
            for (int k = 0; k < pl; ++k) pattern += text[start + k];
            benchmarkRow(std::to_string(tl), text, pattern, reps);
        }
    }
    const std::string worstText(100000, 'a');
    const std::string worstPattern = std::string(49, 'a') + "b";
    benchmarkRow("худший случай", worstText, worstPattern, 20);
    const std::string manyText(100000, 'a');
    benchmarkRow("повторы", manyText, std::string(10, 'a'), 20);
}

void duplicatesTask() {
    const Words r = tasks::removeDuplicates(seq.edited);
    showWords("Последовательность без повторяющихся слов:", r);
    std::cout << "Удалено слов: " << seq.edited.size() - r.size() << "\n";
}

bool selfTest() {
    bool ok = true;
    auto check = [&](bool cond, const char* name) {
        if (!cond) {
            std::cout << "Самопроверка не пройдена: " << name << "\n";
            ok = false;
        }
    };
    std::mt19937 gen(7);
    for (int t = 0; t < 2000; ++t) {
        const std::string text = randomText(gen, static_cast<int>(gen() % 60), 2);
        const std::string pattern = randomText(gen, 1 + static_cast<int>(gen() % 6), 2);
        const search::Positions a = search::naive(text, pattern);
        check(a == search::kmp(text, pattern), "КМП");
        check(a == search::boyerMoore(text, pattern), "Бойер-Мур");
    }
    check(text::parse("  hello   WORLD ,, a1b2 .").cleaned == "Hello World, A1b2.", "редактирование текста");
    check(text::parse("x ...  y .").cleaned == "X... Y.", "многоточие");
    check(text::parse("a....b").cleaned == "A. B.", "лишние знаки");
    check(text::fixCase("hELLo1") == "Hello1", "регистр слова");
    return ok;
}

void demo() {
    const std::string sample = "  data   LeVeL  a1b2c3   hello ,, 12345 aabb  banana 987 x9y  7 level .";
    std::cout << "Исходная строка: \"" << sample << "\"\n";
    loadRaw(sample);
    std::cout << "\n=== Выборка слов ===\n";
    for (int id = 1; id <= 6; ++id) selectionTask(id);
    std::cout << "\n=== Преобразование слов ===\n";
    for (int id = 1; id <= 7; ++id) transformTask(id, "a1");
    std::cout << "\n=== Поиск подстроки \"an\" ===\n";
    searchTask("an");
    std::cout << "\n=== Сравнение алгоритмов ===\n";
    benchmark();
    std::cout << "\n=== ИДЗ ===\n";
    duplicatesTask();
}

void printMenu() {
    std::cout << "\n=== Меню ===\n"
              << " 1 - ввод последовательности (клавиатура / файл)\n"
              << " 2 - показать исходный и отредактированный текст\n"
              << " 3 - слова в обратном порядке\n"
              << " 4 - слова в алфавитном порядке\n"
              << " 5 - слова без цифр\n"
              << " 6 - слова с одинаковыми буквами\n"
              << " 7 - слова, где первая буква встречается ещё раз\n"
              << " 8 - буквы, затем цифры, затем смешанные\n"
              << " 9 - первая буква прописная\n"
              << "10 - количество символов в словах\n"
              << "11 - удалить заданные буквы и цифры\n"
              << "12 - цифры заменить на буквы\n"
              << "13 - цифры в конец слов\n"
              << "14 - слова вертикально\n"
              << "15 - слова в колонках\n"
              << "16 - поиск подстроки (линейный, КМП, Бойер-Мур)\n"
              << "17 - сравнение скорости алгоритмов поиска\n"
              << "18 - ИДЗ: удаление повторяющихся слов\n"
              << "19 - демонстрация на примере\n"
              << " 0 - выход\n";
}

}

int main() {
    setupConsole();
    if (!selfTest()) return 1;
    std::cout << std::fixed << std::setprecision(2);

    for (;;) {
        printMenu();
        int cmd = -1;
        if (!readInt("Выбор: ", cmd)) {
            if (std::cin.eof()) break;
            continue;
        }
        if (cmd == 0) break;
        if (cmd == 1) { inputSequence(); continue; }
        if (cmd == 17) { benchmark(); continue; }
        if (cmd == 19) { demo(); continue; }
        if (cmd < 1 || cmd > 18) { std::cout << "Неизвестный пункт меню.\n"; continue; }
        if (!requireLoaded()) continue;

        if (cmd == 2) showSequence();
        else if (cmd >= 3 && cmd <= 8) selectionTask(cmd - 2);
        else if (cmd == 11) removeCharsTask();
        else if (cmd >= 9 && cmd <= 15) transformTask(cmd - 8, "");
        else if (cmd == 16) searchInput();
        else if (cmd == 18) duplicatesTask();
    }
    return 0;
}
