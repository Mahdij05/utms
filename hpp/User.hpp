#include "include.hpp"
#include "functions.hpp"
#include "Course.hpp"

#ifndef USER_HPP
#define USER_HPP

class User
{
public:
    User(string _id, string _name, string _password);
    virtual void print_personal_info(vector<string> &output) = 0;
    virtual bool has_offered_course(CourseOffer *course) = 0;
    virtual void print_post(vector<string> &output, int post_id);
    virtual void print_personal_page(vector<string> &output);
    virtual string get_major() { return {}; }
    void send_notification(NotificationState notification_state);
    void receive_notification(string notification_message);
    void print_post_titles(vector<string> &output);
    bool is_id_equals(string the_id);
    void login(string the_password);
    void add_post(string title, string message, string image_path = "");
    void set_profile_photo(string photo_address);
    void delete_profile_photo();
    void delete_post(int post_id);
    void connect(User *the_user);
    void add_to_connected_users(User *the_user);
    void print_notification(vector<string> &output);
    UserRole get_role();
    string get_name();
    string get_id();
    string get_profile_photo();
    int get_last_post_id();
    vector<shared_ptr<Post>> get_posts() { return posts; }

protected:
    UserRole role;
    string id;
    string name;
    string password;
    string profile_photo_address;
    int last_post_id;
    int last_notification_id;
    vector<User *> connected_users;
    vector<shared_ptr<Post>> posts;
    vector<Notification> notifications;
};

class Admin : public User
{
public:
    Admin(string id, string name, string password);
    void print_personal_info(vector<string> &output);
    bool has_offered_course(CourseOffer *course) { return false; }

private:
};

#endif