#include "../hpp/Course.hpp"
#include "../hpp/User.hpp"
#include "../hpp/Student.hpp"

ClassTime::ClassTime(string time)
{
    time_format = time;
    day = time.substr(0, time.find(':'));
    start_hour = stoi(time.substr(time.find(':') + 1, time.find('-')));
    end_hour = stoi(time.substr(time.find('-') + 1));
}

bool ClassTime::interferes(ClassTime the_time)
{
    if (the_time.day_equals(day))
    {
        if (start_hour <= the_time.get_start_hour() && end_hour > the_time.get_start_hour())
            return true;
        if (start_hour < the_time.get_end_hour() && end_hour >= the_time.get_end_hour())
            return true;
    }
    return false;
}

int ClassTime::get_start_hour()
{
    return start_hour;
}

int ClassTime::get_end_hour()
{
    return end_hour;
}

bool ClassTime::day_equals(string the_day)
{
    return (day == the_day);
}

string ClassTime::get_time_format()
{
    return time_format;
}

CourseOffer::CourseOffer(Course *_course, string _time, int _id, string _professor_name, string _capacity, string _exam_date, string _class_number) : time(_time)
{
    id = _id;
    last_post_id = 0;
    capacity = stoi(_capacity);
    course = _course;
    professor_name = _professor_name;
    exam_date = _exam_date;
    class_number = stoi(_class_number);
}

int CourseOffer::get_id()
{
    return id;
}

int CourseOffer::get_prerequisite()
{
    return course->prerequisite;
}

void CourseOffer::print_info(vector<string> &output)
{
    output.push_back(to_string(id) + ' ' + course->name + ' ' + to_string(capacity) + ' ' + professor_name);
}

void CourseOffer::print_detailed_info(vector<string> &output)
{
    output.push_back(to_string(id) + ' ' + course->name + ' ' + to_string(capacity) + ' ' + professor_name + ' ' + time.get_time_format() + ' ' + exam_date + ' ' + to_string(class_number));
}

void CourseOffer::print_channel_info(vector<string> &output)
{
    vector<shared_ptr<ChannelPost>> posts_copy = posts;
    reverse(posts_copy.begin(), posts_copy.end());
    print_detailed_info(output);
    for (auto post : posts_copy)
        post->print_title(output);
}

void CourseOffer::print_channel_post(vector<string> &output, int post_id)
{
    print_detailed_info(output);
    auto post = find_if(posts.begin(), posts.end(), [post_id](shared_ptr<ChannelPost> p)
                        { return p->get_id() == post_id; });
    if (post == posts.end())
        throw runtime_error(NOT_FOUND_ERR);
    (*post)->print_details(output);
}

void CourseOffer::add_post(vector<User *> users, string author_name, string title, string message, string image_path)
{
    posts.push_back(make_shared<ChannelPost>(last_post_id + 1, title, message, author_name, image_path));
    last_post_id++;
    for (User *user : users)
        if (user->has_offered_course(this) || is_ta(user))
            user->receive_notification(to_string(id) + ' ' + course->name + ": " + NEW_COURSE_POST_NOTIF);
}

void CourseOffer::add_ta(User *student)
{
    tas.push_back(student);
}

bool CourseOffer::class_time_interferes(CourseOffer *the_offer)
{
    return time.interferes(the_offer->get_time());
}

bool CourseOffer::exam_date_interferes(CourseOffer *the_offer)
{
    return exam_date == the_offer->get_exam_date();
}

ClassTime CourseOffer::get_time()
{
    return time;
}

string CourseOffer::get_exam_date()
{
    return exam_date;
}

bool CourseOffer::contains_major(int major_id)
{
    return (find(course->majors_id.begin(), course->majors_id.end(), major_id) != course->majors_id.end());
}

bool CourseOffer::is_prerequisite_satisfied(int semester)
{
    return (semester >= course->prerequisite);
}

bool CourseOffer::is_ta(User *user)
{
    return find(tas.begin(), tas.end(), user) != tas.end();
}

string CourseOffer::get_name()
{
    return course->name;
}

Post::Post(int _id, string _title, string _message, string _image_path)
{
    id = _id;
    title = _title;
    message = _message;
    image_path = _image_path;
}

Post::Post(int _id, string _title, string _message)
{
    id = _id;
    title = _title;
    message = _message;
}

void Post::print_title(vector<string> &output)
{
    output.push_back(to_string(id) + ' ' + title);
}

void Post::print_details(vector<string> &output)
{
    output.push_back(to_string(id) + ' ' + title + ' ' + message);
}

int Post::get_id()
{
    return id;
}

TaForm::TaForm(CourseOffer *_course, int id, string message)
    : Post(id, "TA form for " + _course->get_name() + " course", message)
{
    course = _course;
}

void TaForm::print_details(vector<string> &output)
{
    Post::print_title(output);
    course->print_detailed_info(output);
    output.push_back(message);
}

void TaForm::add_ta_request(Student *student)
{
    if (student->get_semester() <= course->get_prerequisite())
        throw runtime_error(PERMISSION_DENIED_ERR);
    applicants.push_back(student);
}

void TaForm::close()
{
    cout << "We have received " << applicants.size() << " requests for the teaching assistant position" << endl;
    for (int i = 0; i < applicants.size(); i++)
    {
        cout << applicants[i]->get_id() << ' ' << applicants[i]->get_name() << ' ' << applicants[i]->get_semester() << ": ";
        string result;
        string notification = to_string(course->get_id()) + ' ' + course->get_name() + ": ";
        getline(cin, result);
        if (result == "accept")
        {
            applicants[i]->receive_notification(notification + TA_REQUEST_ACCEPT_NOTIF);
            course->add_ta(applicants[i]);
        }
        else if (result == "reject")
        {
            applicants[i]->receive_notification(notification + TA_REQUEST_REJECT_NOTIF);
        }
        else
            i--;
        cout << endl;
    }
}

ChannelPost::ChannelPost(int id, string title, string message, string _author_name, string image_path)
    : Post(id, title, message, image_path)
{
    author_name = _author_name;
}

void ChannelPost::print_details(vector<string> &output)
{
    output.push_back(to_string(id) + ' ' + author_name + ' ' + title + ' ' + message);
}

void ChannelPost::print_title(vector<string> &output)
{
    output.push_back(to_string(id) + ' ' + author_name + ' ' + title);
}