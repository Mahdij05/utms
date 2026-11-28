#ifndef HANDLERS_HPP_INCLUDE
#define HANDLERS_HPP_INCLUDE

#include "include.hpp"
#include "Utms.hpp"
#include "../server/server.hpp"
#include "User.hpp"

class SecuredShowFile : public ShowFile
{
public:
    SecuredShowFile(string file_path, string file_type, Utms *u, UserRole role = USER);
    Response *callback(Request *) override;

protected:
    Utms *utms;
    UserRole required_role;
};

class SecuredShowPage : public SecuredShowFile
{
public:
    SecuredShowPage(string file_path, Utms *u, UserRole role = USER) : SecuredShowFile(file_path, "text/" + utils::getExtension(file_path), u, role) {}
};

class LoginHandler : public RequestHandler
{
public:
    LoginHandler(Utms *u) { utms = u; }
    Response *callback(Request *) override;

private:
    Utms *utms;
};

class LogoutHandler : public RequestHandler
{
public:
    LogoutHandler(Utms *u) { utms = u; }
    Response *callback(Request *) override;

private:
    Utms *utms;
};

class PostHandler : public RequestHandler
{
public:
    PostHandler(Utms *u) { utms = u; }
    Response *callback(Request *) override;

private:
    Utms *utms;
};

class UploadHandler : public RequestHandler
{
public:
    Response *callback(Request *) override;
};

class MainPageHandler : public RequestHandler
{
public:
    MainPageHandler(Utms *u) { utms = u; }
    Response *callback(Request *) override;

private:
    Utms *utms;
};

class NewProfilePhotoHandler : public RequestHandler
{
public:
    NewProfilePhotoHandler(Utms *u) { utms = u; }
    Response *callback(Request *) override;

private:
    Utms *utms;
};

class RemoveProfilePhotoHandler : public RequestHandler
{
public:
    RemoveProfilePhotoHandler(Utms *u) { utms = u; }
    Response *callback(Request *) override;

private:
    Utms *utms;
};

class ProfilePhotoHandler : public RequestHandler
{
public:
    ProfilePhotoHandler(Utms *u) { utms = u; }
    Response *callback(Request *) override;

private:
    Utms *utms;
};

class OfferedCoursesHandler : public RequestHandler
{
public:
    OfferedCoursesHandler(Utms *u) { utms = u; }
    Response *callback(Request *) override;

private:
    Utms *utms;
};

class TakeCourseHandler : public RequestHandler
{
public:
    TakeCourseHandler(Utms *u) { utms = u; }
    Response *callback(Request *) override;

private:
    Utms *utms;
};

class AddCourseHandler : public RequestHandler
{
public:
    AddCourseHandler(Utms *u) { utms = u; }
    Response *callback(Request *) override;

private:
    Utms *utms;
};

class DeleteCourseHandler : public RequestHandler
{
public:
    DeleteCourseHandler(Utms *u) { utms = u; }
    Response *callback(Request *) override;

private:
    Utms *utms;
};

class TakenCoursesHandler : public RequestHandler
{
public:
    TakenCoursesHandler(Utms *u) { utms = u; }
    Response *callback(Request *) override;

private:
    Utms *utms;
};

class PersonalPageHandler : public RequestHandler
{
public:
    PersonalPageHandler(Utms *u) { utms = u; }
    Response *callback(Request *) override;

private:
    Utms *utms;
};

class PostImageHandler : public RequestHandler
{
public:
    PostImageHandler(Utms *u) { utms = u; }
    Response *callback(Request *) override;

private:
    Utms *utms;
};

#endif // HANDLERS_HPP_INCLUDE