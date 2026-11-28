#include "include.hpp"
#include "User.hpp"

#ifndef STUDENT_HPP
#define STUDENT_HPP

class Student : public User
{
public:
    Student(string id, string name, string password, Major _major, int _semester);
    bool has_offered_course(CourseOffer *course);
    void print_personal_info(vector<string> &output);
    void take_course(CourseOffer *course_offer);
    void check_interference(CourseOffer *course_offer);
    void print_taken_courses(vector<string> &output);
    void delete_course(CourseOffer *taken_course);
    int get_semester();
    string get_major() { return major.name; }
    vector<CourseOffer *> get_taken_courses() { return taken_courses; }

private:
    vector<CourseOffer *> taken_courses;
    int semester;
    Major major;
};

#endif