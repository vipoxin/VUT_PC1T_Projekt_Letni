#include "include/input.hpp"
#include <algorithm>
#include <cctype>
#include <charconv>
#include <expected>
#include <iostream>
#include <string>

std::optional<std::string> get_user_input()
{
        // pi1();
        std::cout << "Dej mi neco: " << std::flush;

        std::string text;
        if (!std::getline(std::cin, text))
                return std::nullopt; // an error or interrupt
        return text;
}

bool is_input_valid(std::string_view s)
{
        constexpr std::string_view allowed = "+-*/^(),. ";
        return s.size() <= 99 // parser fails on 99+ anyways
               && std::ranges::all_of(s, [&](unsigned char c) { // yummy lambda
                          return std::isalnum(c) || allowed.contains((char)c);
                  });
}

std::expected<std::string, std::string>
i_walk_input_emplace_vars(const i_pamet &mem, std::basic_string<char> tmp)
{
        for (size_t iter = 0; iter < tmp.size(); iter++) {
                if (!std::isupper((unsigned char)tmp[iter]))
                        continue;
                size_t idx = iter;
                while (idx < tmp.size() &&
                       std::isupper((unsigned char)tmp[idx]))
                        idx++;

                std::string name = tmp.substr(iter, idx - iter);
                if (idx < tmp.size() && tmp[idx] == '(')
                        return std::unexpected("'" + name +
                                               "(' is not allowed, "
                                               "function names are lowercase");

                auto slot = mem.memory.find(name);
                if (slot == mem.memory.end())
                        return std::unexpected("Memory '" + name +
                                               "' is not set");

                char buf[32];
                auto res = std::to_chars(buf, buf + sizeof(buf), slot->second);
                std::string d(buf, res.ptr);
                tmp.replace(iter, idx - iter, d);

                iter += d.length();
        }
        return tmp;
}
//;set <VAR> <VAR>

std::expected<std::string, std::string>
set_mem_named(i_pamet &mem, std::string dst, std::string src)
{
        if (src.length() < 1 || dst.length() < 1)
                return std::unexpected("No SRC or DST specified");
        if (!std::ranges::all_of(
                src + dst, [&](unsigned char c) { return std::isupper(c); }))
                return std::unexpected(
                    "Variable names are not capital"); // Ugly, but concise :3
        auto slot = mem.memory.find(src);
        if (slot == mem.memory.end())
                return std::unexpected("Memory '" + src + "' is not set");

        mem.memory[dst] = slot->second;
        return "Memory '" + dst + "' set";
}

void pamet_nastav_posledni(i_pamet &mem, double d)
{
        mem.memory["ANS"] = d;
}
void strip_spaces(std::string *input)
{
    input->erase(std::remove_if(input->begin(), input->end(),
                                [](unsigned char c) { return std::isspace(c); }),
                 input->end());

}