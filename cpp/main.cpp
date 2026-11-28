#include "../hpp/include.hpp"
#include "../hpp/Utms.hpp"
#include "../server/server.hpp"
#include "../hpp/handlers.hpp"

int main(int argc, char *argv[])
{
    delete_images(PROFILE_PHOTO_PATH, "default_profile_photo.png");
    delete_images(POST_IMAGE_PATH);
    string majors_file_path = argv[1];
    string students_file_path = argv[2];
    string courses_file_path = argv[3];
    string professors_file_path = argv[4];
    Utms utms(majors_file_path, students_file_path, courses_file_path, professors_file_path);
    try
    {
        int port = argc > 1 ? stoi(argv[5]) : 5000;
        Server server(port);
        map_server_paths(server, &utms);
        cout << "Server running on port: " << port << endl;
        server.run();
    }
    catch (const invalid_argument &ex)
    {
        cerr << ex.what() << endl;
    }
    catch (const Server::Exception &ex)
    {
        cerr << ex.getMessage() << endl;
    }
    return 0;
}