#ifndef FUNCTIONS_HPP
#define FUNCTIONS_HPP

class Post;
class User;
class Response;
class Utms;
class Server;
#include "include.hpp"
#include "../utils/response.hpp"

void map_server_paths(Server &server, Utms *utms);
void map_get_method_paths(Server &server, Utms *utms);
void map_post_method_paths(Server &server, Utms *utms);
vector<string> split_string(string str, char delimiter);
string split_arguement(string command_line);
void set_method_and_command(string input, string &method, string &command);
void arithmetic_id_pattern_check(string id);
void natural_id_pattern_check(string id);
string number_pattern_check(string number, NumberPattern pattern);
void arg_delimiter_check(string input);
void delete_images(string directory_path, string exclusion = "");
vector<pair<string, string>> match_arg_pairs(string args);
string main_page_unique_options(UserRole role);
string user_specification(User *user);
string personal_page_specification(User *user);
string profile_photo(User *user);
Response *error_page_response(string error_message, User *current_user);

#endif