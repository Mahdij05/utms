#include "include.hpp"
#include "User.hpp"
#include "Course.hpp"

#ifndef PROFESSOR_HPP
#define PROFESSOR_HPP

class Professor : public User
{
public:
    Professor(string id, string name, string password, Major _major, string _position);
    void print_personal_info(vector<string> &output);
    bool has_offered_course(CourseOffer *course);
    void offer_course(CourseOffer *new_offer, vector<User *> users);
    void send_notification(NotificationState notification_state, vector<User *> users);
    void check_interference(CourseOffer *the_offer);
    void add_ta_form(CourseOffer *course, string message);
    void add_ta_request(Student *student, int form_id);
    void close_ta_form(int form_id);
    shared_ptr<TaForm> find_ta_form(int id);
    string get_major() { return major.name; }
    string get_position() { return position; }

private:
    string position;
    Major major;
    vector<CourseOffer *> offered_courses;
};

#endif