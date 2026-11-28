#include "../hpp/handlers.hpp"

SecuredShowFile::SecuredShowFile(string file_path, string file_type, Utms *u, UserRole role) : ShowFile(file_path, file_type)
{
    utms = u;
    required_role = role;
}

Response *SecuredShowFile::callback(Request *req)
{
    try
    {
        if (required_role == USER)
            utms->verify_user_login();
        else
            utms->verify_user_role(utms->get_current_user(), required_role);
    }
    catch (const runtime_error &ex)
    {
        return error_page_response(ex.what(), utms->get_current_user());
    }
    return ShowFile::callback(req);
}

Response *LoginHandler::callback(Request *req)
{
    string username = req->getBodyParam("username");
    string password = req->getBodyParam("password");

    try
    {
        utms->login(username, password);
    }
    catch (runtime_error &ex)
    {
        return error_page_response(ex.what(), utms->get_current_user());
    }
    return Response::redirect("/main_page");
}

Response *LogoutHandler::callback(Request *req)
{
    try
    {
        utms->logout();
    }
    catch (runtime_error &ex)
    {
        return error_page_response(ex.what(), utms->get_current_user());
    }
    return Response::redirect("/");
}

Response *MainPageHandler::callback(Request *req)
{
    try
    {
        utms->verify_user_login();
    }
    catch (runtime_error &ex)
    {
        return error_page_response(ex.what(), utms->get_current_user());
    }
    Response *res = new Response();
    res->setHeader("Content-Type", "text/html");
    User *user = utms->get_current_user();
    res->setSessionId(user->get_id());
    ostringstream body;

    body
        << "<!DOCTYPE html>" << endl
        << "<html lang=\"en\">" << endl
        << "<head>" << endl
        << "  <meta charset=\"UTF-8\">" << endl
        << "  <meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">" << endl
        << "  <title>Main Page</title>" << endl
        << "  <link rel=\"stylesheet\" type=\"text/css\" href=\"/styles\">" << endl
        << "</head>" << endl
        << "<body>" << endl
        << "  <div class=\"container\">" << endl
        << "    <div class=\"user-info\">" << endl
        << "      <img src=\"/profile_photo.png\" alt=\"profile photo\"class=\"profile-image\" ><br>" << endl
        << "      <p>" << user->get_id() << "</p>" << endl
        << "      <p>" << user->get_name() << "</p>" << endl
        << user_specification(user)
        << "    </div>" << endl
        << "    <div class=\"user-actions\">" << endl
        << "      <a href=\"upload_post\">Upload posts</a><br>" << endl
        << "      <a href=\"profile_photo\">Change profile photo</a><br>" << endl
        << "      <a href=\"offered_courses\">Show offered courses</a><br>" << endl
        << "      <a href=\"personal_page\">Search for others' personal pages</a><br>" << endl
        << main_page_unique_options(user->get_role())
        << "      <form method=\"post\" action=\"/logout\" style=\"display:inline;\">" << endl
        << "        <button type=\"submit\" class=\"red\">Logout</button>" << endl
        << "      </form>" << endl
        << "    </div>" << endl
        << "  </div>" << endl
        << "</body>" << endl
        << "</html>" << endl;

    res->setBody(body.str());
    return res;
}

Response *PostHandler::callback(Request *req)
{
    try
    {
        utms->verify_user_login();
    }
    catch (runtime_error &ex)
    {
        return error_page_response(ex.what(), utms->get_current_user());
    }
    User *user = utms->get_current_user();
    string message = req->getBodyParam("message");
    string title = req->getBodyParam("title");
    string image_path = req->getBodyParam("image");
    string saved_image_name("");
    if (image_path != NO_IMAGE)
    {
        saved_image_name = user->get_id() + "_post_" + to_string(user->get_last_post_id() + 1) + IMAGE_SUFFIX;
        utils::writeToFile(image_path, POST_IMAGE_PATH + saved_image_name);
    }
    user->add_post(title, message, saved_image_name);
    return Response::redirect("/main_page");
}

Response *NewProfilePhotoHandler::callback(Request *req)
{
    try
    {
        utms->verify_user_login();
    }
    catch (runtime_error &ex)
    {
        return error_page_response(ex.what(), utms->get_current_user());
    }
    User *user = utms->get_current_user();
    string image_path = req->getBodyParam("image");
    string saved_image_name = user->get_id() + "_profile" + IMAGE_SUFFIX;
    utils::writeToFile(image_path, PROFILE_PHOTO_PATH + saved_image_name);
    user->set_profile_photo(saved_image_name);
    return Response::redirect("/main_page");
}

Response *RemoveProfilePhotoHandler::callback(Request *req)
{
    try
    {
        utms->verify_user_login();
    }
    catch (runtime_error &ex)
    {
        return error_page_response(ex.what(), utms->get_current_user());
    }
    utms->get_current_user()->delete_profile_photo();
    return Response::redirect("/main_page");
}

Response *ProfilePhotoHandler::callback(Request *req)
{
    Response *res = new Response();
    res->setHeader("Content-Type", "image/png");
    res->setBody(utils::readFile(PROFILE_PHOTO_PATH + profile_photo(utms->find_user_by_id(req->getSessionId()))));
    return res;
}

Response *OfferedCoursesHandler::callback(Request *req)
{
    try
    {
        utms->verify_user_login();
    }
    catch (runtime_error &ex)
    {
        return error_page_response(ex.what(), utms->get_current_user());
    }
    Response *res = new Response();
    res->setHeader("Content-Type", "text/html");
    vector<CourseOffer *> courses = utms->get_course_offers();
    if (courses.empty())
    {
        delete res;
        return error_page_response(EMPTY_ERR, utms->get_current_user());
    }
    ostringstream body;
    body
        << "<!DOCTYPE html>\n"
        << "<html lang=\"en\">\n"
        << "<head>\n"
        << "  <meta charset=\"UTF-8\">\n"
        << "  <meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n"
        << "  <title>Course Offers</title>\n"
        << "  <link rel=\"stylesheet\" type=\"text/css\" href=\"/styles\">" << endl
        << "</head>\n"
        << "<body>\n"
        << "<div class=\"navbar\">"
        << "  <a class=\"red\" href=\"/logout\">Logout</a>"
        << "  <a href=\"/main_page\">Return</a>"
        << "</div>"
        << "  <h1>Course Offers</h1>\n"
        << "  <table>\n"
        << "    <thead>\n"
        << "      <tr>\n"
        << "        <th>ID</th>\n"
        << "        <th>Name</th>\n"
        << "        <th>Professor</th>\n"
        << "        <th>Capacity</th>\n"
        << "        <th>Class-Time</th>\n"
        << "        <th>Exam-Date</th>\n"
        << "        <th>Class-Number</th>\n"
        << "      </tr>\n"
        << "    </thead>\n"
        << "    <tbody>\n";

    for (CourseOffer *course : courses)
    {
        body
            << "      <tr>\n"
            << "        <td>" << course->get_id() << "</td>\n"
            << "        <td>" << course->get_name() << "</td>\n"
            << "        <td>" << course->get_professor() << "</td>\n"
            << "        <td>" << course->get_capacity() << "</td>\n"
            << "        <td>" << course->get_time().get_time_format() << "</td>\n"
            << "        <td>" << course->get_exam_date() << "</td>\n"
            << "        <td>" << course->get_class_number() << "</td>\n"
            << "      </tr>\n";
    }

    body
        << "    </tbody>\n"
        << "  </table>\n"
        << "</body>\n"
        << "</html>\n";

    res->setBody(body.str());
    return res;
}

Response *TakeCourseHandler::callback(Request *req)
{
    try
    {
        utms->verify_user_role(utms->get_current_user(), STUDENT);
        utms->take_course(req->getBodyParam("course_id"));
    }
    catch (runtime_error &ex)
    {
        return error_page_response(ex.what(), utms->get_current_user());
    }
    return Response::redirect("/main_page");
}

Response *AddCourseHandler::callback(Request *req)
{
    try
    {
        utms->verify_user_role(utms->get_current_user(), ADMIN);
        utms->add_course_offer(req->getBodyParam("course_id"), req->getBodyParam("professor_id"), req->getBodyParam("capacity"),
                               req->getBodyParam("time"), req->getBodyParam("exam_date"), req->getBodyParam("class_number"));
    }
    catch (runtime_error &ex)
    {
        return error_page_response(ex.what(), utms->get_current_user());
    }
    return Response::redirect("/main_page");
}

Response *DeleteCourseHandler::callback(Request *req)
{
    try
    {
        utms->verify_user_role(utms->get_current_user(), STUDENT);
        utms->delete_course(req->getBodyParam("course_id"));
    }
    catch (runtime_error &ex)
    {
        return error_page_response(ex.what(), utms->get_current_user());
    }
    return Response::redirect("/main_page");
}

Response *TakenCoursesHandler::callback(Request *req)
{
    try
    {
        utms->verify_user_role(utms->get_current_user(), STUDENT);
    }
    catch (runtime_error &ex)
    {
        return error_page_response(ex.what(), utms->get_current_user());
    }
    Response *res = new Response();
    res->setHeader("Content-Type", "text/html");
    Student *student = dynamic_cast<Student *>(utms->get_current_user());
    vector<CourseOffer *> courses = student->get_taken_courses();
    if (courses.empty())
    {
        delete res;
        return error_page_response(EMPTY_ERR, utms->get_current_user());
    }
    ostringstream body;
    body
        << "<!DOCTYPE html>\n"
        << "<html lang=\"en\">\n"
        << "<head>\n"
        << "  <meta charset=\"UTF-8\">\n"
        << "  <meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n"
        << "  <title>Course Offers</title>\n"
        << "  <link rel=\"stylesheet\" type=\"text/css\" href=\"/styles\">" << endl
        << "</head>\n"
        << "<body>\n"
        << "<div class=\"navbar\">"
        << "  <a class=\"red\" href=\"/logout\">Logout</a>"
        << "  <a href=\"/main_page\">Return</a>"
        << "</div>"
        << "  <h1>Course Offers</h1>\n"
        << "  <table>\n"
        << "    <thead>\n"
        << "      <tr>\n"
        << "        <th>ID</th>\n"
        << "        <th>Name</th>\n"
        << "        <th>Professor</th>\n"
        << "        <th>Capacity</th>\n"
        << "        <th>Class-Time</th>\n"
        << "        <th>Exam-Date</th>\n"
        << "        <th>Class-Number</th>\n"
        << "      </tr>\n"
        << "    </thead>\n"
        << "    <tbody>\n";

    for (CourseOffer *course : courses)
    {
        body
            << "      <tr>\n"
            << "        <td>" << course->get_id() << "</td>\n"
            << "        <td>" << course->get_name() << "</td>\n"
            << "        <td>" << course->get_professor() << "</td>\n"
            << "        <td>" << course->get_capacity() << "</td>\n"
            << "        <td>" << course->get_time().get_time_format() << "</td>\n"
            << "        <td>" << course->get_exam_date() << "</td>\n"
            << "        <td>" << course->get_class_number() << "</td>\n"
            << "      </tr>\n";
    }

    body
        << "    </tbody>\n"
        << "  </table>\n"
        << "</body>\n"
        << "</html>\n";

    res->setBody(body.str());
    return res;
}

Response *PersonalPageHandler::callback(Request *req)
{
    try
    {
        utms->verify_user_login();
    }
    catch (runtime_error &ex)
    {
        return error_page_response(ex.what(), utms->get_current_user());
    }
    Response *res = new Response();
    res->setHeader("Content-Type", "text/html");
    User *user;
    try
    {
        user = utms->find_user_by_id(number_pattern_check(req->getBodyParam("id"), ARITHMETIC));
    }
    catch (runtime_error &ex)
    {
        delete res;
        return error_page_response(ex.what(), utms->get_current_user());
    }
    res->setSessionId(user->get_id());
    auto posts = user->get_posts();
    reverse(posts.begin(), posts.end());
    ostringstream body;
    body
        << "<!DOCTYPE html>" << endl
        << "<html lang=\"en\">" << endl

        << "<head>" << endl
        << "  <meta charset=\"UTF-8\">" << endl
        << "  <meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">" << endl
        << "  <title>" << user->get_name() << "'s Page</title>" << endl
        << "  <link rel=\"stylesheet\" type=\"text/css\" href=\"/styles\">" << endl
        << "</head>" << endl

        << "<body>" << endl
        << "<div class=\"navbar\">"
        << "  <a class=\"red\" href=\"/logout\">Logout</a>"
        << "  <a href=\"/main_page\">Return</a>"
        << "</div>"
        << "<h1>User Profile:</h1><br>"
        << "  <div>" << endl
        << "    <img src=\"/profile_photo.png\" alt = \"profile_photo\" class=\"profile-image\" ></img><br>" << endl
        << "    " << user->get_name() << "<br>" << endl
        << "    " << personal_page_specification(user) << "<br>" << endl
        << "  </div>" << endl

        << "  <div><hr>" << endl
        << "<h1>User Posts:</h1><br>";

    int i = 0;
    for (auto post : posts)
    {
        body
            << "    <div>" << endl;

        if (post->get_image_name() != NO_IMAGE)
            body << "      <img src =\"/post_image.png?image_name=" << post->get_image_name() << "\" alt=\"post_image_" << i + 1
                 << "\" class=\"post-image\"></img><br>" << endl;

        body
            << "      <b>Title:</b> " << post->get_title() << "<br>"
            << "      <b>Message:</b> " << post->get_message() << "<br>"
            << "    </div> <hr>";
        i++;
    }
    if (i == 0)
        body << "<br><h2>No Posts Added, Yet!</h2>";
    res->setBody(body.str());
    return res;
}

Response *PostImageHandler::callback(Request *req)
{
    Response *res = new Response();
    res->setHeader("Content-Type", "image/png");
    res->setBody(utils::readFile(POST_IMAGE_PATH + req->getQueryParam("image_name")));
    return res;
}