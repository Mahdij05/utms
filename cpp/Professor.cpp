#include "../hpp/Professor.hpp"

Professor::Professor(string id, string name, string password, Major _major, string _position) : User(id, name, password)
{
    position = _position;
    major = _major;
    role = PROFESSOR;
}

void Professor::print_personal_info(vector<string> &output)
{
    string offered_courses_name("");
    for (CourseOffer *offered_course : offered_courses)
        offered_courses_name += offered_course->get_name() + ",";
    if (!offered_courses_name.empty())
    {
        offered_courses_name = offered_courses_name.substr(0, offered_courses_name.size() - 1);
    }
    output.push_back(name + ' ' + major.name + ' ' + position + ' ' + offered_courses_name);
}

bool Professor::has_offered_course(CourseOffer *course)
{
    return (find(offered_courses.begin(), offered_courses.end(), course) != offered_courses.end());
}

void Professor::offer_course(CourseOffer *new_offer, vector<User *> users)
{
    check_interference(new_offer);
    if (!new_offer->contains_major(major.id))
    {
        delete new_offer;
        throw runtime_error(PERMISSION_DENIED_ERR);
    }
    offered_courses.push_back(new_offer);
    send_notification(NEW_COURSE, users);
}

void Professor::send_notification(NotificationState notification_state, vector<User *> users)
{
    string notification_message = id + ' ' + name + ": ";
    switch (notification_state)
    {
    case NEW_POST:
        notification_message += NEW_POST_NOTIF;
        break;
    case NEW_COURSE:
        notification_message += NEW_COURSE_NOTIF;
        break;
    case GET_COURSE:
        notification_message += GET_COURSE_NOTIF;
        break;
    case DELETE_COURSE:
        notification_message += DELETE_COURSE_NOTIF;
        break;
    case TA_FORM:
        notification_message += TA_FORM_NOTIF;
    default:
        break;
    }
    for (User *user : users)
        user->receive_notification(notification_message);
}

void Professor::check_interference(CourseOffer *the_offer)
{
    for (CourseOffer *course : offered_courses)
        if (course->class_time_interferes(the_offer))
        {
            delete the_offer;
            throw runtime_error(PERMISSION_DENIED_ERR);
        }
}

void Professor::add_ta_form(CourseOffer *course, string message)
{
    auto found_course = find(offered_courses.begin(), offered_courses.end(), course);
    if (found_course == offered_courses.end())
        throw runtime_error(PERMISSION_DENIED_ERR);
    posts.push_back(make_shared<TaForm>(course, last_post_id + 1, message));
    User::send_notification(TA_FORM);
    last_post_id++;
}

void Professor::add_ta_request(Student *student, int form_id)
{
    find_ta_form(form_id)->add_ta_request(student);
}

void Professor::close_ta_form(int form_id)
{
    shared_ptr<TaForm> form = find_ta_form(form_id);
    form->close();
    posts.erase(find(posts.begin(), posts.end(), dynamic_pointer_cast<Post>(form)));
    form.reset();
}

shared_ptr<TaForm> Professor::find_ta_form(int form_id)
{
    auto form_it = find_if(posts.begin(), posts.end(), [form_id](shared_ptr<Post> p)
                           { return (p->get_id() == form_id); });
    if (form_it == posts.end())
        throw runtime_error(NOT_FOUND_ERR);
    shared_ptr<TaForm> form = dynamic_pointer_cast<TaForm>(*(form_it));
    if (form)
        return form;
    else
        throw runtime_error(NOT_FOUND_ERR);
}