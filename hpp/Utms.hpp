#include "include.hpp"
#include "User.hpp"
#include "Student.hpp"
#include "Professor.hpp"
#include "Course.hpp"

#pragma once

class Utms
{
public:
    Utms(string majors_file_path, string students_file_path, string courses_file_path, string professors_file_path);
    ~Utms();
    void login(string id, string password);
    void logout();
    void add_post(string image_path, string title, string message);
    void add_course_offer(string course_id, string professor_id, string capacity, string time, string exam_date, string class_number);
    void delete_course(string course_id);
    void take_course(string course_id);
    User *find_user_by_id(string id);
    User *get_current_user();
    vector<CourseOffer *> get_course_offers() { return course_offers; }
    void verify_user_login();
    void verify_user_role(User *the_user, UserRole role);

private:
    void read_majors_file(string majors_file_path);
    void read_courses_file(string courses_file_path);
    void read_students_file(string students_file_path);
    void read_professors_file(string professors_file_path);
    Major find_major(int id);
    string arguement(string arg_prefix, NumberPattern pattern = NONE);
    Course *find_course(int id);
    CourseOffer *find_offered_course(int id);
    int last_course_offer_id;
    User *current_user;
    vector<Major> majors;
    vector<User *> users;
    vector<Course> courses;
    vector<CourseOffer *> course_offers;
};