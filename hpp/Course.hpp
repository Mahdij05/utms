#include "include.hpp"

#ifndef COURSE_HPP
#define COURSE_HPP

class User;
class Student;
class Post;
class ChannelPost;

class ClassTime
{
public:
    ClassTime(string time);
    bool interferes(ClassTime the_time);
    int get_start_hour();
    int get_end_hour();
    bool day_equals(string the_day);
    string get_time_format();

private:
    string time_format;
    string day;
    int start_hour;
    int end_hour;
};

typedef struct Channel
{

} Channel;

typedef struct Course
{
    int id;
    string name;
    int credit;
    int prerequisite;
    vector<int> majors_id;
} Course;

class CourseOffer
{
public:
    CourseOffer(Course *_course, string _time, int _id, string _professor_name, string _capacity, string _exam_date, string _class_number);
    int get_id();
    int get_prerequisite();
    int get_capacity() { return capacity; }
    int get_class_number() { return class_number; }
    void print_info(vector<string> &output);
    void print_detailed_info(vector<string> &output);
    void print_channel_info(vector<string> &output);
    void print_channel_post(vector<string> &output, int post_id);
    void add_post(vector<User *> users, string author_name, string title, string message, string image_path = "");
    void add_ta(User *student);
    bool class_time_interferes(CourseOffer *the_offer);
    bool exam_date_interferes(CourseOffer *the_offer);
    bool contains_major(int major_id);
    bool is_prerequisite_satisfied(int semester);
    bool is_ta(User *user);
    string get_name();
    string get_professor() { return professor_name; }
    ClassTime get_time();
    string get_exam_date();

private:
    int id;
    int class_number;
    int capacity;
    int last_post_id;
    string professor_name;
    ClassTime time;
    string exam_date;
    Course *course;
    vector<shared_ptr<ChannelPost>> posts;
    vector<User *> tas;
};

class Post
{
public:
    Post(int _id, string _title, string _message, string _image_path);
    Post(int _id, string _title, string _message);
    virtual void print_details(vector<string> &output);
    virtual void print_title(vector<string> &output);
    int get_id();
    string get_message() { return message; }
    string get_title() { return title; }
    string get_image_name() { return image_path; }

protected:
    int id;
    string title;
    string message;
    string image_path;
};

class TaForm : public Post
{
public:
    TaForm(CourseOffer *_course, int id, string message);
    void print_details(vector<string> &output);
    void add_ta_request(Student *student);
    void close();

private:
    vector<Student *> applicants;
    CourseOffer *course;
};

class ChannelPost : public Post
{
public:
    ChannelPost(int id, string title, string message, string _author_name, string image_path = "");
    void print_details(vector<string> &output);
    void print_title(vector<string> &output);

private:
    string author_name;
};

#endif