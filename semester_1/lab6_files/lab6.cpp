#include <chrono>
#include <ctime>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <locale>
#include <string>

std::time_t Now() {
    auto now = std::chrono::system_clock::now();
    return std::chrono::system_clock::to_time_t(now);
}

auto FormatTime(time_t time, bool is_utc_format = false) {
#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable: 4996)
#elif defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wdeprecated-declarations"
#endif

    return is_utc_format
        ? std::put_time(std::gmtime(&time), "%d.%m.%Y %H:%M:%S")
        : std::put_time(std::localtime(&time), "%d.%m.%Y %H:%M:%S");

#if defined(_MSC_VER)
#pragma warning(pop)
#elif defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
}

int nod(int a, int b) {
    while (b) {
        a %= b;
        std::swap(a, b);
    }
    return a;
}

int main() {
    std::setlocale(LC_ALL, "RU");

   
    std::ofstream createInput("input.txt");
    std::cout << "Вводите строки с дробями (для завершения введите пустую строку и нажмите Enter):\n";
    std::string line;
    while (std::getline(std::cin, line)) {
        if (line.empty()) {
            break; 
        }
        createInput << line << std::endl;
    }
    createInput.close(); 

    
    std::ofstream log("log.txt");

    log << FormatTime(Now(), false) << " | opening file \"input.txt\"" << std::endl;
    std::ifstream input("input.txt");
    if (!input.is_open()) {
        log << FormatTime(Now(), false) << " | failed to open \"input.txt\"" << std::endl;
        log << FormatTime(Now(), false) << " | program has ended with code 1" << std::endl;
        return 1;
    }
    log << FormatTime(Now(), false) << " | file \"input.txt\" has been opened successfully" << std::endl;

    log << FormatTime(Now(), false) << " | opening file \"output.txt\"" << std::endl;
    std::ofstream output("output.txt");
    if (!output.is_open()) {
        log << FormatTime(Now(), false) << " | failed to open \"output.txt\"" << std::endl;
        log << FormatTime(Now(), false) << " | program has ended with code 1" << std::endl;
        return 1;
    }
    log << FormatTime(Now(), false) << " | file \"output.txt\" has been opened successfully" << std::endl;

    log << FormatTime(Now(), false) << " | reading lines from \"input.txt\"" << std::endl;

    std::string s;
    while (std::getline(input, s)) {
        if (!s.empty() && s.back() == '\r') {
            s.pop_back();
        }
        if (s.empty()) continue;

        log << FormatTime(Now(), false) << " | got line: \"" << s << "\"" << std::endl;
        log << FormatTime(Now(), false) << " | reducing fractions in line" << std::endl;

        std::string neww;
        std::string result = "";
        int len = s.size();
        size_t razd;

        while ((razd = s.find('|')) != std::string::npos) {
            std::string neww = s.substr(0, razd);
            s.erase(0, razd + 1);
            size_t slash = neww.find('/');
            if (slash != std::string::npos) {
                std::string chisl = neww.substr(0, slash);
                std::string znam = neww.substr(slash + 1);

                int chislitel = std::stoi(chisl);
                int znamenatel = std::stoi(znam);

                int delitel = nod(chislitel, znamenatel);

                chislitel /= delitel;
                znamenatel /= delitel;

                if (!result.empty()) {
                    result += "|";
                }
                result += std::to_string(chislitel) + "/" + std::to_string(znamenatel);
            }
        }
        if (!s.empty()) {
            std::string neww = s;
            size_t slash = neww.find('/');
            if (slash != std::string::npos) {
                std::string chisl = neww.substr(0, slash);
                std::string znam = neww.substr(slash + 1);

                int chislitel = std::stoi(chisl);
                int znamenatel = std::stoi(znam);

                int delitel = nod(chislitel, znamenatel);

                chislitel /= delitel;
                znamenatel /= delitel;

                if (!result.empty()) {
                    result += "|";
                }
                result += std::to_string(chislitel) + "/" + std::to_string(znamenatel);
            }
        }

        log << FormatTime(Now(), false) << " | reduced fractions: " << result << std::endl;
        log << FormatTime(Now(), false) << " | writing result to \"output.txt\"" << std::endl;

        output << result << std::endl;
    }

    input.close();
    output.close();

    log << FormatTime(Now(), false) << " | program has ended with code 0" << std::endl;
    log.close();

    

    return 0;
}
