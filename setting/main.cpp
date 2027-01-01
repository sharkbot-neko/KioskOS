#include <iostream>
#include <string>
#include <fstream>
#include <chrono>
#include <thread>
#include <unistd.h>

std::string webURLPageText = "/usr/local/etc/kiosk-os/webpage_url.txt";

void printLog(std::string log) {
    std::cout << "[Log] " + log + "\n";
}

void printError(std::string log) {
    std::cout << "\033[31m[Error] " + log + "\033[0m\n";
}

std::string getWebPageURL() {
    std::ifstream ifs(webURLPageText);
    if (!ifs) {
        printError("Please register using option '3'.");
        return "error";
    }

    std::string line;
    std::getline(ifs, line);
    
    return line;
}

bool is_root() {
    return ::geteuid() == 0;
}

void processStart() {
    std::string webpageURL = getWebPageURL();

    if (webpageURL == "error") {
        return;
    }

    execlp(
        "chromium",
        "chromium",
        "--kiosk",
        webpageURL.c_str(),
        (char*)nullptr
    );

    perror("Failed to start Chromium");
}

void installChromium() {
    std::system("sudo apt update");
    std::system("sudo apt upgrade -y");
    std::system("sudo apt install chromium nano -y");
}

void printOptions() {
    std::cout << "1: StartChromium\n";
    std::cout << "2: Install(Update)Package\n";
    std::cout << "3: SetWebURL\n";
    std::cout << "4: OpenConsole\n";
    std::cout << "exit: Exit\n\n";
}

int main() {
    std::cout << "\033[1;38;5;208m==Welcome to KioskOS==\033[0m\nPlease select an option\n\n";
    printOptions();

    while (true) {
        std::string option;
        std::cout << "Option: ";
        if (std::getline(std::cin, option)) {
            if (option == "1") {
                if (is_root()) {
                    printLog("To return to the console, please run 'kiosk-os-setting' again without root privileges.");
                    return 0;
                }

                processStart();
            } else if (option == "2") {
                installChromium();
            } else if (option == "3") {
                std::string webpage_url;
                std::cout << "WebPageURL: ";
                if (std::getline(std::cin, webpage_url)) {
                    std::ofstream ofs(webURLPageText);
                    ofs << webpage_url;

                    printLog("SettingFilePath: " + webURLPageText);
                    printLog("The webpage URL has been successfully set");

                    printLog("Please run 'kiosk-os-setting' again to return to the console.");

                    return 0;
                } else {
                    printError("Input is invalid.");
                }
            } else if (option == "4") {
                printLog("Go to the console.");
                system("bash");
                return 0;
            } else if (option == "exit") {
                return 0;
            } else {
                printError("The specified option is invalid.");
            }
        } else {
            printError("Input is invalid.");
        }
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
    return 0;
}