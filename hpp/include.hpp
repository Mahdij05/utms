#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <memory>
// #include <regex>
#include <map>
#include <cstdlib>
#include <filesystem>
using namespace std;

#ifndef INCLUDE_HPP
#define INCLUDE_HPP

const char FILES_DELIM = ',';
const char ARGS_DELIM = '?';
const char QUOT = '\"';
// const string INPUT_PATTERN = R"(^([a-zA-Z_]+\s+"[^"]*"|[a-zA-Z_]+\s+[^ "]+)(\s+([a-zA-Z_]+\s+"[^"]*"|[a-zA-Z_]+\s+[^ "]+))*$)";
// const string ARG_PATTERN = R"(([a-zA-Z_]+)\s+\"([^"]*)\"|([a-zA-Z_]+)\s+([^ "]+))";
const string EMPTY_ERR = "Empty";
const string NOT_FOUND_ERR = "Not Found";
const string BAD_REQUEST_ERR = "Bad Request";
const string PERMISSION_DENIED_ERR = "Permission Denied";
const string STR_NOT_FOUND = "";
const string ADMIN_PASSWORD = "UT_account";
const string ADMIN_ID = "0";
const string ADMIN_NAME = "UT_account";
const string NEW_POST_NOTIF = "New Post";
const string NEW_COURSE_NOTIF = "New Course Offering";
const string GET_COURSE_NOTIF = "Get Course";
const string DELETE_COURSE_NOTIF = "Delete Course";
const string TA_FORM_NOTIF = "New Form";
const string TA_REQUEST_ACCEPT_NOTIF = "Your request to be a teaching assistant has been accepted.";
const string TA_REQUEST_REJECT_NOTIF = "Your request to be a teaching assistant has been rejected.";
const string NEW_COURSE_POST_NOTIF = "New Course Post";
const string NO_MATCH = "";
const string NO_IMAGE = "";
const string DEFAULT_PROFILE_PHOTO = "default_profile_photo.png";
const string PROFILE_PHOTO_PATH = "image/profile/";
const string POST_IMAGE_PATH = "image/post/";
const string IMAGE_SUFFIX = ".png";
const int INT_NOT_FOUND = -1;
inline const void *EMPTY = nullptr;

enum UserRole
{
    ADMIN,
    STUDENT,
    PROFESSOR,
    USER
};

enum NotificationState
{
    NEW_POST,
    NEW_COURSE,
    GET_COURSE,
    DELETE_COURSE,
    TA_FORM
};

enum NumberPattern
{
    ARITHMETIC,
    NATURAL,
    NONE
};

// enum ArgPatternCapturingGroup
// {
//     QUOTED_PREFIX = 1,
//     QUOTED_ARG = 2,
//     NON_QUOTED_PREFIX = 3,
//     NON_QUOTED_ARG = 4
// };

#include "functions.hpp"

typedef struct Major
{
    int id;
    string name;
} Major;

typedef struct Notification
{
    int id;
    string message;
} Notification;

#endif