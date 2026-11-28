#include "../hpp/User.hpp"

User::User(string _id, string _name, string _password)
{
    id = _id;
    name = _name;
    password = _password;
    last_post_id = 0;
    last_notification_id = 0;
}

void User::print_post_titles(vector<string> &output)
{
    vector<shared_ptr<Post>> posts_copy = posts;
    reverse(posts_copy.begin(), posts_copy.end());
    for (int i = 0; i < posts_copy.size(); i++)
        posts_copy[i]->print_title(output);
}

void User::print_personal_page(vector<string> &output)
{
    print_personal_info(output);
    print_post_titles(output);
}

void User::print_post(vector<string> &output, int post_id)
{
    print_personal_info(output);
    auto the_post = find_if(posts.begin(), posts.end(), [post_id](shared_ptr<Post> p)
                            { return p->get_id() == post_id; });
    if (the_post == posts.end())
        throw runtime_error(NOT_FOUND_ERR);
    (*the_post)->print_details(output);
}

bool User::is_id_equals(string the_id)
{
    return (the_id == id);
}

void User::login(string the_password)
{
    if (the_password != password)
        throw runtime_error(PERMISSION_DENIED_ERR);
}

void User::add_post(string title, string message, string image_path)
{
    posts.push_back(make_shared<Post>(last_post_id + 1, title, message, image_path));
    last_post_id++;
    send_notification(NEW_POST);
}

void User::set_profile_photo(string photo_address)
{
    profile_photo_address = photo_address;
}

void User::delete_profile_photo()
{
    profile_photo_address.clear();
}

void User::delete_post(int post_id)
{
    for (int i = 0; i < posts.size(); i++)
    {
        if (posts[i]->get_id() == post_id)
        {
            posts[i].reset();
            posts.erase(posts.begin() + i);
            return;
        }
    }
    throw runtime_error(NOT_FOUND_ERR);
}

void User::connect(User *the_user)
{
    if (find(connected_users.begin(), connected_users.end(), the_user) != connected_users.end())
    {
        throw runtime_error(BAD_REQUEST_ERR);
    }
    add_to_connected_users(the_user);
    the_user->add_to_connected_users(this);
}

void User::add_to_connected_users(User *the_user)
{
    connected_users.push_back(the_user);
}

void User::send_notification(NotificationState notification_state)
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
        break;
    default:
        break;
    }
    for (User *user : connected_users)
        user->receive_notification(notification_message);
}

void User::receive_notification(string notification_message)
{
    notifications.push_back({last_notification_id, notification_message});
    last_notification_id++;
}

void User::print_notification(vector<string> &output)
{
    if (notifications.empty())
        throw runtime_error(EMPTY_ERR);
    reverse(notifications.begin(), notifications.end());
    for (Notification notif : notifications)
        output.push_back(notif.message);
    notifications.clear();
    last_notification_id = 0;
}

UserRole User::get_role()
{
    return role;
}

string User::get_name()
{
    return name;
}

string User::get_id()
{
    return id;
}

string User::get_profile_photo()
{
    return profile_photo_address;
}

int User::get_last_post_id()
{
    return last_post_id;
}

Admin::Admin(string id, string name, string password) : User(id, name, password)
{
    role = ADMIN;
}

void Admin::print_personal_info(vector<string> &output)
{
    output.push_back(ADMIN_NAME);
}