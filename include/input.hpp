#pragma once
#include <map>
#include <stdlib.h>
#include <string>
#include <string_view>
#include <optional>
#include <expected>


typedef struct {
        std::map<std::string, double> memory;
} i_pamet;

std::optional<std::string> get_user_input();
bool is_input_valid(std::string_view s);
std::expected<std::string, std::string>
i_walk_input_emplace_vars(const i_pamet &mem, std::string tmp);
std::expected<std::string, std::string>set_mem_named(i_pamet &mem, std::string dst, std::string src);

void pamet_nastav_posledni(i_pamet &mem, double d);

void strip_spaces(std::string *);