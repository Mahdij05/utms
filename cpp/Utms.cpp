#include "../hpp/include.hpp"
#include "../hpp/Utms.hpp"

Utms::Utms(string majors_file_path, string students_file_path, string courses_file_path, string professors_file_path)
{
    read_majors_file(majors_file_path);
    read_courses_file(courses_file_path);
    read_students_file(students_file_path);
    read_professors_file(professors_file_path);
    User *admin = new Admin(ADMIN_ID, ADMIN_NAME, ADMIN_PASSWORD);
    for (User *user : users)
        admin->connect(user);
    users.push_back(admin);
    current_user = (User *)EMPTY;
    last_course_offer_id = 0;
}

void Utms::read_majors_file(string majors_file_path)
{
    ifstream majors_file(majors_file_path);
    string temp;
    getline(majors_file, temp);
    while (getline(majors_file, temp))
    {
        vector<string> tokens = split_string(temp, FILES_DELIM);
        Major the_major;
        the_major.id = stoi(tokens[0]);
        the_major.name = tokens[1];
        majors.push_back(the_major);
    }
    majors_file.close();
}

void Utms::read_courses_file(string courses_file_path)
{
    ifstream courses_file(courses_file_path);
    string temp;
    getline(courses_file, temp);
    while (getline(courses_file, temp))
    {
        vector<string> tokens = split_string(temp, FILES_DELIM);
        vector<string> majors_id_str = split_string(tokens[4], ';');
        vector<int> majors_id;
        for (string major_id : majors_id_str)
            majors_id.push_back(stoi(major_id));
        courses.push_back({stoi(tokens[0]), tokens[1], stoi(tokens[2]), stoi(tokens[3]), majors_id});
    }
    courses_file.close();
}

void Utms::read_students_file(string students_file_path)
{
    ifstream students_file(students_file_path);
    string temp;
    getline(students_file, temp);
    while (getline(students_file, temp))
    {
        vector<string> tokens = split_string(temp, FILES_DELIM);
        Major student_major = find_major(stoi(tokens[2]));
        users.push_back(new Student(tokens[0], tokens[1], tokens[4], student_major, stoi(tokens[3])));
    }
    students_file.close();
}

void Utms::read_professors_file(string professors_file_path)
{
    ifstream professors_file(professors_file_path);
    string temp;
    getline(professors_file, temp);
    while (getline(professors_file, temp))
    {
        vector<string> tokens = split_string(temp, FILES_DELIM);
        Major professor_major = find_major(stoi(tokens[2]));
        users.push_back(new Professor(tokens[0], tokens[1], tokens[4], professor_major, tokens[3]));
    }
    professors_file.close();
}

Major Utms::find_major(int id)
{
    for (int i = 0; i < majors.size(); i++)
        if (id == majors[i].id)
            return majors[i];
    throw runtime_error(NOT_FOUND_ERR);
}

void Utms::take_course(string course_id)
{
    verify_user_role(current_user, STUDENT);
    dynamic_cast<Student *>(current_user)->take_course(find_offered_course(stoi(number_pattern_check(course_id, NATURAL))));
}

void Utms::login(string id, string password)
{
    if (current_user != EMPTY)
        throw runtime_error(PERMISSION_DENIED_ERR);
    User *the_user = find_user_by_id(id);
    the_user->login(password);
    current_user = the_user;
}

void Utms::logout()
{
    verify_user_login();
    current_user = (User *)EMPTY;
}

void Utms::add_post(string image_path, string title, string message)
{
    if (image_path == NO_IMAGE)
        current_user->add_post(title, message, image_path);
    else
        current_user->add_post(title, message);
}

void Utms::add_course_offer(string course_id, string professor_id, string capacity, string time, string exam_date, string class_number)
{
    verify_user_role(current_user, ADMIN);
    User *course_professor = find_user_by_id(number_pattern_check(professor_id, ARITHMETIC));
    verify_user_role(course_professor, PROFESSOR);
    CourseOffer *new_course_offer =
        new CourseOffer(find_course(stoi(number_pattern_check(course_id, NATURAL))),
                        time, last_course_offer_id + 1, course_professor->get_name(),
                        number_pattern_check(capacity, NATURAL), exam_date, number_pattern_check(class_number, NATURAL));
    dynamic_cast<Professor *>(course_professor)->offer_course(new_course_offer, users);
    course_offers.push_back(new_course_offer);
    last_course_offer_id++;
}

void Utms::delete_course(string course_id)
{
    verify_user_role(current_user, STUDENT);
    dynamic_cast<Student *>(current_user)->delete_course(find_offered_course(stoi(number_pattern_check(course_id, NATURAL))));
}

User *Utms::find_user_by_id(string id)
{
    for (User *the_user : users)
        if (the_user->is_id_equals(id))
            return the_user;
    throw runtime_error(NOT_FOUND_ERR);
}

void Utms::verify_user_login()
{
    if (current_user == EMPTY)
        throw runtime_error(PERMISSION_DENIED_ERR);
}

void Utms::verify_user_role(User *the_user, UserRole role)
{
    verify_user_login();
    if (the_user->get_role() != role)
        throw runtime_error(PERMISSION_DENIED_ERR);
}

Course *Utms::find_course(int id)
{
    for (Course &course : courses)
        if (id == course.id)
            return &course;
    throw runtime_error(NOT_FOUND_ERR);
}

CourseOffer *Utms::find_offered_course(int id)
{
    for (CourseOffer *course_offer : course_offers)
        if (id == course_offer->get_id())
            return course_offer;
    throw runtime_error(NOT_FOUND_ERR);
}

User *Utms::get_current_user()
{
    return current_user;
}

Utms::~Utms()
{
    for (CourseOffer *c_o : course_offers)
        delete c_o;
    for (User *u : users)
        delete u;
}