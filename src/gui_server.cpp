#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include <map>
#include <algorithm>
#include <cctype>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#include "TextIndex.h"
#include "Person.h"
#include "IndexBuilder.h"
#include "DynamicArray.h"
#include "BSTDictionary.h"
#include "BSTSet.h"

using namespace lab;

static const std::size_t MAX_REQUEST_SIZE = 1024 * 1024; // 1 МБ

// ---------- Вспомогательные функции ----------

std::string urlDecode(const std::string& str) {
    std::string result;
    for (std::size_t i = 0; i < str.length(); ++i) {
        if (str[i] == '%' && i + 2 < str.length()) {
            int value = 0;
            std::istringstream is(str.substr(i + 1, 2));
            if (is >> std::hex >> value) {
                result += static_cast<char>(value);
                i += 2;
            } else {
                result += str[i];
            }
        } else if (str[i] == '+') {
            result += ' ';
        } else {
            result += str[i];
        }
    }
    return result;
}

std::string htmlEscape(const std::string& s) {
    std::string out;
    for (char c : s) {
        switch (c) {
        case '&': out += "&amp;"; break;
        case '<': out += "&lt;"; break;
        case '>': out += "&gt;"; break;
        case '"': out += "&quot;"; break;
        case '\'': out += "&#39;"; break;
        default: out += c;
        }
    }
    return out;
}

// Разбор тела формы "a=1&b=2" в словарь (значения уже декодированы)
std::map<std::string, std::string> parseForm(const std::string& body) {
    std::map<std::string, std::string> form;
    std::size_t pos = 0;
    while (pos <= body.size()) {
        std::size_t amp = body.find('&', pos);
        if (amp == std::string::npos) amp = body.size();
        std::string pair = body.substr(pos, amp - pos);
        std::size_t eq = pair.find('=');
        if (eq != std::string::npos) {
            form[urlDecode(pair.substr(0, eq))] = urlDecode(pair.substr(eq + 1));
        }
        pos = amp + 1;
    }
    return form;
}

std::string getField(const std::map<std::string, std::string>& form, const std::string& key) {
    auto it = form.find(key);
    return it == form.end() ? "" : it->second;
}

// Читает HTTP-запрос целиком: метод, путь и тело (по Content-Length)
bool readRequest(int fd, std::string& method, std::string& path, std::string& body) {
    std::string data;
    char buf[4096];
    std::size_t headerEnd = std::string::npos;

    while (headerEnd == std::string::npos) {
        ssize_t n = read(fd, buf, sizeof(buf));
        if (n <= 0) return false;
        data.append(buf, static_cast<std::size_t>(n));
        if (data.size() > MAX_REQUEST_SIZE) return false;
        headerEnd = data.find("\r\n\r\n");
    }

    std::string headers = data.substr(0, headerEnd);
    std::istringstream requestLine(headers);
    requestLine >> method >> path;

    std::size_t contentLength = 0;
    std::string lower = headers;
    std::transform(lower.begin(), lower.end(), lower.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    std::size_t cl = lower.find("content-length:");
    if (cl != std::string::npos) {
        try {
            contentLength = std::stoul(headers.substr(cl + 15));
        } catch (...) {
            return false;
        }
    }
    if (contentLength > MAX_REQUEST_SIZE) return false;

    body = data.substr(headerEnd + 4);
    while (body.size() < contentLength) {
        ssize_t n = read(fd, buf, sizeof(buf));
        if (n <= 0) return false;
        body.append(buf, static_cast<std::size_t>(n));
    }
    body.resize(contentLength);
    return true;
}

bool sendAll(int fd, const std::string& data) {
    std::size_t sent = 0;
    while (sent < data.size()) {
        ssize_t n = send(fd, data.c_str() + sent, data.size() - sent, MSG_NOSIGNAL);
        if (n <= 0) return false;
        sent += static_cast<std::size_t>(n);
    }
    return true;
}

std::string pagesToString(const DynamicArray<int>& pages) {
    std::string s;
    for (std::size_t i = 0; i < pages.size(); ++i) {
        s += std::to_string(pages[i]);
        if (i != pages.size() - 1) s += ", ";
    }
    return s;
}

std::string peopleToHtml(const DynamicArray<Person*>& found) {
    std::string s = "<ul>";
    for (std::size_t i = 0; i < found.size(); ++i) {
        s += "<li>" + htmlEscape(found[i]->GetFullName()) +
             " (born " + std::to_string(found[i]->GetBirthYear()) + ")</li>";
    }
    s += "</ul>";
    return s;
}

// ---------- Состояние данных, загруженных из файлов ----------

BSTDictionary<std::string, DynamicArray<int>> fileTextIndex;
bool fileTextIndexBuilt = false;

BSTDictionary<std::string, DynamicArray<Person*>> filePeopleIndex;
DynamicArray<Person> filePeopleList;
bool filePeopleIndexBuilt = false;

// ---------- HTML-страница ----------

std::string getHtmlResponse(const std::string& body) {
    std::string html;
    html += "<html><head><meta charset='utf-8'><title>Lab 2 GUI</title>";
    html += "<style>";
    html += "body { font-family: Arial, sans-serif; background-color: #f4f4f9; color: #333; margin: 0; padding: 20px; }";
    html += ".container { max-width: 900px; margin: 0 auto; background: white; padding: 20px; border-radius: 8px; box-shadow: 0 0 10px rgba(0,0,0,0.1); margin-bottom: 20px;}";
    html += "h1 { color: #2c3e50; text-align: center;} h2 { color: #34495e; border-bottom: 2px solid #eee; padding-bottom: 10px; }";
    html += ".grid { display: flex; gap: 20px; } .col { flex: 1; }";
    html += "form { margin-bottom: 20px; padding: 15px; background: #f9f9f9; border-radius: 5px; border: 1px solid #ddd; }";
    html += "input[type='text'], input[type='number'], textarea { padding: 8px; margin: 5px 0; border: 1px solid #ccc; border-radius: 4px; width: 100%; box-sizing: border-box; }";
    html += "textarea { height: 100px; resize: vertical; }";
    html += "button { background-color: #3498db; color: white; padding: 10px 15px; border: none; border-radius: 4px; cursor: pointer; margin-top: 5px; width: 100%; font-size: 14px;}";
    html += "button:hover { background-color: #2980b9; }";
    html += "ul { list-style-type: none; padding: 0; } li { padding: 8px; border-bottom: 1px solid #eee; }";
    html += ".error { color: red; font-weight: bold; } .success { color: green; font-weight: bold; }";
    html += "</style></head><body>";

    html += "<div class='container'>";
    html += "<h1>Lab 2: Search & Indexing</h1>";
    html += "<div class='grid'>";

    html += "<div class='col'>";
    html += "<h2>1. Alphabetical Index</h2>";

    html += "<form method='POST' action='/search-manual-text'>";
    html += "<h3>Manual Input</h3>";
    html += "Enter text:<br><input type='text' name='text' placeholder='...'><br>";
    html += "Page Size:<br><input type='number' name='size' value='100'><br>";
    html += "Search word:<br><input type='text' name='word'><br>";
    html += "<button type='submit'>Build & Search</button>";
    html += "</form>";

    html += "<form method='POST' action='/build-text-file'>";
    html += "<h3>From File</h3>";
    html += "<button type='submit'>Load Text from data/text.txt</button>";
    html += "</form>";

    html += "<form method='POST' action='/search-file-word'>";
    html += "Search in loaded file by word:<br><input type='text' name='word'><br>";
    html += "<button type='submit'>Search File Data</button>";
    html += "</form>";

    html += "<form method='POST' action='/unique-words'>";
    html += "<h3>Unique Words (ISet)</h3>";
    html += "Extract unique words using BSTSet:<br>";
    html += "<input type='text' name='text' placeholder='Enter text...'><br>";
    html += "<button type='submit'>Extract</button>";
    html += "</form>";
    html += "</div>";

    html += "<div class='col'>";
    html += "<h2>2. People Indexing</h2>";

    html += "<form method='POST' action='/search-manual-person'>";
    html += "<h3>Manual Input</h3>";
    html += "Enter people (FirstName LastName Year, one per line):<br>";
    html += "<textarea name='people_data' placeholder='Ivan Ivanov 1990&#10;Petr Petrov 1985'></textarea><br>";
    html += "Search by last name:<br><input type='text' name='lastname'><br>";
    html += "<button type='submit'>Build & Search</button>";
    html += "</form>";

    html += "<form method='POST' action='/build-people-file'>";
    html += "<h3>From File</h3>";
    html += "<button type='submit'>Load People from data/people.txt</button>";
    html += "</form>";

    html += "<form method='POST' action='/search-file-person'>";
    html += "Search in loaded file by last name:<br><input type='text' name='lastname'><br>";
    html += "<button type='submit'>Search File Data</button>";
    html += "</form>";
    html += "</div>";

    html += "</div>";
    html += "</div>";

    html += "<div class='container'><h2>Results:</h2>" + body + "</div>";
    html += "</body></html>";

    std::string header = "HTTP/1.1 200 OK\r\n"
                         "Content-Type: text/html; charset=utf-8\r\n"
                         "Content-Length: " + std::to_string(html.size()) + "\r\n"
                         "Connection: close\r\n\r\n";
    return header + html;
}

// ---------- Обработчики маршрутов ----------

std::string handleManualText(const std::map<std::string, std::string>& form) {
    std::string text = getField(form, "text");
    std::string word = getField(form, "word");
    std::string sizeStr = getField(form, "size");

    if (text.empty()) return "<p class='error'>Error: Text is empty.</p>";

    int pageSize = 0;
    try {
        pageSize = std::stoi(sizeStr);
    } catch (...) {
        return "<p class='error'>Error: Page size must be a number.</p>";
    }
    if (pageSize <= 0) return "<p class='error'>Error: Page size must be positive.</p>";

    auto index = TextIndex::BuildIndex(text, pageSize);
    std::string out = "<p class='success'>Index built for manual text! Unique words: " +
                      std::to_string(index.Size()) + "</p>";

    if (index.ContainsKey(word)) {
        auto pages = index.Get(word);
        out += "<p class='success'>Word '" + htmlEscape(word) + "' found on pages: " +
               pagesToString(pages) + "</p>";
    } else {
        out += "<p class='error'>Word '" + htmlEscape(word) + "' not found in manual text.</p>";
    }
    return out;
}

std::string handleBuildTextFile() {
    std::ifstream file("../data/text.txt");
    if (!file.is_open()) {
        fileTextIndexBuilt = false;
        return "<p class='error'>Error: Could not open data/text.txt</p>";
    }
    std::stringstream content;
    content << file.rdbuf();
    fileTextIndex = TextIndex::BuildIndex(content.str(), 100);
    fileTextIndexBuilt = true;
    return "<p class='success'>Index built from file! Unique words: " +
           std::to_string(fileTextIndex.Size()) + "</p>";
}

std::string handleSearchFileWord(const std::map<std::string, std::string>& form) {
    if (!fileTextIndexBuilt) return "<p class='error'>Error: Please load text from file first.</p>";

    std::string word = getField(form, "word");
    if (fileTextIndex.ContainsKey(word)) {
        auto pages = fileTextIndex.Get(word);
        return "<p class='success'>Word '" + htmlEscape(word) + "' found on pages: " +
               pagesToString(pages) + "</p>";
    }
    return "<p class='error'>Word '" + htmlEscape(word) + "' not found in file.</p>";
}

std::string handleUniqueWords(const std::map<std::string, std::string>& form) {
    std::string text = getField(form, "text");
    if (text.empty()) return "<p class='error'>Error: Text is empty.</p>";

    BSTSet<std::string> uniqueWords = TextIndex::GetUniqueWords(text);
    std::string out = "<p class='success'>Unique words count: " +
                      std::to_string(uniqueWords.Size()) + "</p><ul>";
    uniqueWords.ForEach([&out](const std::string& w) {
        out += "<li>" + htmlEscape(w) + "</li>";
    });
    out += "</ul>";
    return out;
}

std::string handleManualPerson(const std::map<std::string, std::string>& form) {
    std::string rawData = getField(form, "people_data");
    std::string lastName = getField(form, "lastname");

    DynamicArray<Person> manualPeople;
    std::stringstream ss(rawData);
    std::string first, last;
    int year;
    while (ss >> first >> last >> year) {
        manualPeople.push_back(Person(first, last, year));
    }

    if (manualPeople.empty()) return "<p class='error'>Error: Could not parse people data.</p>";

    // manualPeople живёт до конца функции, поэтому указатели в индексе валидны
    auto index = IndexBuilder::BuildLastNameIndex(manualPeople);
    if (index.ContainsKey(lastName)) {
        auto found = index.Get(lastName);
        return "<p class='success'>Found " + std::to_string(found.size()) +
               " person(s) in manual input:</p>" + peopleToHtml(found);
    }
    return "<p class='error'>No person with last name '" + htmlEscape(lastName) +
           "' in manual input.</p>";
}

std::string handleBuildPeopleFile() {
    // Сначала сбрасываем флаг: индекс хранит указатели на элементы списка
    filePeopleIndexBuilt = false;
    filePeopleList.clear();

    std::ifstream file("../data/people.txt");
    if (!file.is_open()) return "<p class='error'>Error: Could not open data/people.txt</p>";

    std::string first, last;
    int year;
    while (file >> first >> last >> year) {
        filePeopleList.push_back(Person(first, last, year));
    }
    // Индекс строим только после того, как список перестал расти
    filePeopleIndex = IndexBuilder::BuildLastNameIndex(filePeopleList);
    filePeopleIndexBuilt = true;
    return "<p class='success'>Loaded " + std::to_string(filePeopleList.size()) +
           " people from file. Index built!</p>";
}

std::string handleSearchFilePerson(const std::map<std::string, std::string>& form) {
    if (!filePeopleIndexBuilt) return "<p class='error'>Error: Please load people from file first.</p>";

    std::string lastName = getField(form, "lastname");
    if (filePeopleIndex.ContainsKey(lastName)) {
        auto found = filePeopleIndex.Get(lastName);
        return "<p class='success'>Found " + std::to_string(found.size()) +
               " person(s) in file:</p>" + peopleToHtml(found);
    }
    return "<p class='error'>No person with last name '" + htmlEscape(lastName) + "' in file.</p>";
}

// ---------- main ----------

int main() {
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        std::perror("socket");
        return 1;
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in address;
    std::memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(8080);

    if (bind(server_fd, reinterpret_cast<sockaddr*>(&address), sizeof(address)) < 0) {
        std::perror("bind");
        close(server_fd);
        return 1;
    }
    if (listen(server_fd, 16) < 0) {
        std::perror("listen");
        close(server_fd);
        return 1;
    }

    std::cout << "GUI Server started. Open in browser: http://localhost:8080\n";

    while (true) {
        int new_socket = accept(server_fd, nullptr, nullptr);
        if (new_socket < 0) continue;

        std::string method, path, body;
        if (!readRequest(new_socket, method, path, body)) {
            close(new_socket);
            continue;
        }

        std::string responseBody;

        if (method == "POST") {
            auto form = parseForm(body);

            if (path == "/search-manual-text")        responseBody = handleManualText(form);
            else if (path == "/build-text-file")      responseBody = handleBuildTextFile();
            else if (path == "/search-file-word")     responseBody = handleSearchFileWord(form);
            else if (path == "/unique-words")         responseBody = handleUniqueWords(form);
            else if (path == "/search-manual-person") responseBody = handleManualPerson(form);
            else if (path == "/build-people-file")    responseBody = handleBuildPeopleFile();
            else if (path == "/search-file-person")   responseBody = handleSearchFilePerson(form);
        }

        sendAll(new_socket, getHtmlResponse(responseBody));
        close(new_socket);
    }

    close(server_fd);
    return 0;
}