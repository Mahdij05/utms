#include "../hpp/functions.hpp"
#include "../hpp/Professor.hpp"
#include "../hpp/Student.hpp"
#include "../utils/response.hpp"
#include "../hpp/handlers.hpp"
#include "../hpp/Utms.hpp"
#include "../server/server.hpp"

void map_server_paths(Server &server, Utms *utms)
{
    server.setNotFoundErrPage("static/404.html");
    map_get_method_paths(server, utms);
    map_post_method_paths(server, utms);
}

void map_get_method_paths(Server &server, Utms *utms)
{
    server.get("/styles", new ShowFile("static/styles.css", "text/css"));
    server.get("/error_page_styles", new ShowFile("static/error_page_styles.css", "text/css"));
    server.get("/", new ShowPage("static/home.html"));
    server.get("/favicon.ico", new ShowImage("static/favicon.png"));
    server.get("/utms.png", new ShowImage("static/utms.png"));
    server.get("/logout", new LogoutHandler(utms));
    server.get("/not_found_login", new ShowPage("static/not_found_login.html"));
    server.get("/permission_denied_login", new ShowPage("static/permission_denied_login.html"));
    server.get("/main_page", new MainPageHandler(utms));
    server.get("/profile_photo.png", new ProfilePhotoHandler(utms));
    server.get("/upload_post", new SecuredShowPage("static/upload_post.html", utms));
    server.get("/profile_photo", new SecuredShowPage("static/profile_photo.html", utms));
    server.get("/offered_courses", new OfferedCoursesHandler(utms));
    server.get("/take_course", new SecuredShowPage("static/take_course.html", utms, STUDENT));
    server.get("/add_course", new SecuredShowPage("static/add_course.html", utms, ADMIN));
    server.get("/delete_course", new SecuredShowPage("static/delete_course.html", utms, STUDENT));
    server.get("/taken_courses", new TakenCoursesHandler(utms));
    server.get("/personal_page", new SecuredShowPage("static/personal_page.html", utms));
    server.get("/post_image.png", new PostImageHandler(utms));
    server.get("/not_found", new ShowPage("static/not_found.html"));
    server.get("/permission_denied", new ShowPage("static/permission_denied.html"));
    server.get("/bad_request", new ShowPage("static/bad_request.html"));
    server.get("/empty", new ShowPage("static/empty.html"));
}

void map_post_method_paths(Server &server, Utms *utms)
{
    server.post("/login", new LoginHandler(utms));
    server.post("/logout", new LogoutHandler(utms));
    server.post("/upload_post", new PostHandler(utms));
    server.post("/new_profile_photo", new NewProfilePhotoHandler(utms));
    server.post("/remove_profile_photo", new RemoveProfilePhotoHandler(utms));
    server.post("/take_course", new TakeCourseHandler(utms));
    server.post("/add_course", new AddCourseHandler(utms));
    server.post("/delete_course", new DeleteCourseHandler(utms));
    server.post("/personal_page", new PersonalPageHandler(utms));
}

vector<string> split_string(string str, char delimiter)
{
    vector<string> tokens;
    string token;
    istringstream sstr(str);
    while (getline(sstr, token, delimiter))
    {
        tokens.push_back(move(token));
    }
    return tokens;
}

string split_arguement(string command_line)
{
    string args;
    size_t delimiter_pos = command_line.find(ARGS_DELIM);
    if (delimiter_pos == command_line.npos)
        return "";
    try
    {
        return command_line.substr(delimiter_pos + 2);
    }
    catch (out_of_range &ex)
    {
        return "";
    }
}

void arg_delimiter_check(string input)
{
    if (input.find(ARGS_DELIM) == input.npos)
        throw runtime_error(BAD_REQUEST_ERR);
}

void set_method_and_command(string input, string &method, string &command)
{
    stringstream ss;
    ss.str(input);
    ss >> method >> command;
}

void arithmetic_id_pattern_check(string id)
{
    if (id.size() == 0)
        throw runtime_error(BAD_REQUEST_ERR);
    for (int i = 0; i < id.size(); i++)
        if (id[i] < 48 || id[i] > 57)
            throw runtime_error(BAD_REQUEST_ERR);
}

void natural_id_pattern_check(string id)
{
    arithmetic_id_pattern_check(id);
    if (stoi(id) == 0)
        throw runtime_error(BAD_REQUEST_ERR);
}

string number_pattern_check(string number, NumberPattern pattern)
{
    switch (pattern)
    {
    case ARITHMETIC:
        arithmetic_id_pattern_check(number);
        return number;
    case NATURAL:
        natural_id_pattern_check(number);
        return number;
    default:
        return number;
    }
}

// vector<pair<string, string>> match_arg_pairs(string args)
// {
//     vector<pair<string, string>> arg_pairs;
//     regex args_pattern(ARG_PATTERN);

//     sregex_iterator iter(args.begin(), args.end(), args_pattern);
//     sregex_iterator end;

//     while (iter != end)
//     {
//         smatch matches = *iter;
//         string prefix = matches[QUOTED_PREFIX].str().empty() ? matches[NON_QUOTED_PREFIX].str() : matches[QUOTED_PREFIX].str();
//         string arg = matches[QUOTED_ARG].str().empty() ? matches[NON_QUOTED_ARG].str() : matches[QUOTED_ARG].str();
//         arg_pairs.push_back(make_pair(prefix, arg));
//         ++iter;
//     }
//     return arg_pairs;
// }

string main_page_unique_options(UserRole role)
{
    ostringstream body;
    switch (role)
    {
    case STUDENT:
        body
            << "    <a href=\"take_course\">Take a new course</a><br>" << endl
            << "    <a href=\"delete_course\">Delete taken courses</a><br>" << endl
            << "    <a href=\"taken_courses\">Show taken courses</a><br>" << endl;
        break;
    case ADMIN:
        body
            << "    <a href=\"add_course\">Add course</a><br>" << endl;
        break;
    case PROFESSOR:
        body.clear();
        break;
    }
    return body.str();
}

void delete_images(string directory_path, string exclusion)
{
    for (const auto &entry : filesystem::directory_iterator(directory_path))
        if (entry.is_regular_file() && entry.path().extension() == IMAGE_SUFFIX && entry.path().filename() != exclusion)
            filesystem::remove(entry.path());
}

string user_specification(User *user)
{
    ostringstream body;
    switch (user->get_role())
    {
    case STUDENT:
        body
            << "    " << user->get_major() << "<br>" << endl;
        break;
    case ADMIN:
        body.clear();
        break;
    case PROFESSOR:
        body
            << "    " << dynamic_cast<Professor *>(user)->get_position() << "<br>" << endl;
        break;
    }
    return body.str();
}

string personal_page_specification(User *user)
{
    ostringstream body;
    switch (user->get_role())
    {
    case STUDENT:
        body
            << "Student Semester: " << dynamic_cast<Student *>(user)->get_semester();
        break;
    case ADMIN:
        body.clear();
        break;
    case PROFESSOR:
        body
            << "Professor Position: " << dynamic_cast<Professor *>(user)->get_position();
        break;
    }
    return body.str();
}

string profile_photo(User *user)
{
    if (user == EMPTY || user->get_profile_photo() == NO_IMAGE)
        return DEFAULT_PROFILE_PHOTO;
    else
        return user->get_profile_photo();
}

Response *error_page_response(string error_message, User *current_user)
{
    string error_page_url;
    if (error_message == NOT_FOUND_ERR)
    {
        if (current_user == nullptr)
            error_page_url = "/not_found_login";
        else
            error_page_url = "/not_found";
    }
    else if (error_message == BAD_REQUEST_ERR)
    {
        if (current_user == nullptr)
            error_page_url = "/bad_request_login";
        else
            error_page_url = "/bad_request";
    }
    else if (error_message == PERMISSION_DENIED_ERR)
    {
        if (current_user == nullptr)
            error_page_url = "/permission_denied_login";
        else
            error_page_url = "/permission_denied";
    }
    else if (error_message == EMPTY_ERR)
    {
        if (current_user == nullptr)
            error_page_url = "/permission_denied_login";
        else
            error_page_url = "/empty";
    }
    else
        error_page_url = "";
    return Response::redirect(error_page_url);
}