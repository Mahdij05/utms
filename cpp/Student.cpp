#include "../hpp/Student.hpp"

Student::Student(string id, string name, string password, Major _major, int _semester) : User(id, name, password)
{
    semester = _semester;
    major = _major;
    role = STUDENT;
}

void Student::print_personal_info(vector<string> &output)
{
    string taken_courses_name("");
    for (CourseOffer *taken_course : taken_courses)
        taken_courses_name += taken_course->get_name() + ",";
    if (!taken_courses_name.empty())
    {
        taken_courses_name = taken_courses_name.substr(0, taken_courses_name.size() - 1);
    }
    output.push_back(name + ' ' + major.name + ' ' + to_string(semester) + ' ' + taken_courses_name);
}

bool Student::has_offered_course(CourseOffer *course)
{
    return (find(taken_courses.begin(), taken_courses.end(), course) != taken_courses.end());
}

void Student::take_course(CourseOffer *course_offer)
{
    if (!course_offer->contains_major(major.id) || !course_offer->is_prerequisite_satisfied(semester))
        throw runtime_error(PERMISSION_DENIED_ERR);
    check_interference(course_offer);
    taken_courses.push_back(course_offer);
    send_notification(GET_COURSE);
}

void Student::check_interference(CourseOffer *course_offer)
{
    for (CourseOffer *course : taken_courses)
        if (course->exam_date_interferes(course_offer) || course->class_time_interferes(course_offer))
            throw runtime_error(PERMISSION_DENIED_ERR);
}

void Student::print_taken_courses(vector<string> &output)
{
    if (!taken_courses.empty())
    {
        for (CourseOffer *taken_course : taken_courses)
            taken_course->print_detailed_info(output);
    }
    else
        throw runtime_error(EMPTY_ERR);
}

void Student::delete_course(CourseOffer *taken_course)
{
    for (CourseOffer *course : taken_courses)
        if (course == taken_course)
        {
            taken_courses.erase(find(taken_courses.begin(), taken_courses.end(), course));
            send_notification(DELETE_COURSE);
            return;
        }
    throw runtime_error(NOT_FOUND_ERR);
}

int Student::get_semester()
{
    return semester;
}