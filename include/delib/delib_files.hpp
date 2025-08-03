#pragma once

#include <fstream>
#include <string>
#include "delib.hpp"

namespace de::files
{
    // возвращает текст файла как строку
    std::string get_file_text(std::string name);

    // возвращает байты файла как вектор
    std::vector<u8> get_file_bytes(std::string name);

    // возвращает вектор строк файла
    std::vector<std::string> get_file_lines(std::string name);

    // записывает текст в файл
    void set_file_text(std::string name, std::string text);
}

std::string de::files::get_file_text(std::string name)
{
    std::string res = "";
    std::ifstream file(name);
    if (!file.is_open()) {
        throw de::exception::FileNotBeOpened(name);
    }
    char c = 0;
    while (file.get(c)) {
        res += c;
    }
    file.close();
    return res;
}

std::vector<u8> de::files::get_file_bytes(std::string name)
{
    std::vector<u8> res;
    std::ifstream file(name, std::ios::binary);
    if (!file.is_open()) {
        throw de::exception::FileNotBeOpened(name);
    }
    char c;
    while (file.get(c)) {
        res.push_back(c);
    }
    file.close();
    return res;
}

std::vector<std::string> de::files::get_file_lines(std::string name)
{
    std::vector<std::string> res {};
    std::string line {};
    std::ifstream file(name);
    if (!file.is_open()) {
        throw de::exception::FileNotBeOpened(name);
    }
    char c;
    while (file.get(c)) {
        if (c == '\n') {
            res.push_back(line);
            line.clear();
            continue;
        }
        line += c;
    }
    res.push_back(line);
    file.close();
    return res;
}

void de::files::set_file_text(std::string name, std::string text)
{
    std::ofstream file(name);
    if (!file.is_open()) {
        throw de::exception::FileNotBeOpened(name);
    }
    file << text;
    file.close();
}