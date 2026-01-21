#ifndef _CLIENT_
#define _CLIENT_

#define HOST "63.32.125.183"
#define PORT 8081

#define ADMIN_PATH "/api/v1/tema/admin/"
#define USER_PATH "/api/v1/tema/user/"
#define LIBRARY_PATH "/api/v1/tema/library/"
#define CONTENT_TYPE "application/json"

#define INPUT_LENGTH 1000
#define CMD_MAX_LEN 50

void login_admin(int sockfd, char **cookies);
void add_user(int sockfd, char **cookies);
void get_users(int sockfd, char **cookies);
void delete_user(int sockfd, char **cookies);
void logout_admin(int sockfd, char **cookies);
void login_user(int sockfd, char **cookies);
void get_access(int sockfd, char **cookies, char **JWT_token);
void get_movies(int sockfd, char **cookies, char **JWT_token);
void get_movie(int sockfd, char **cookies, char **JWT_token);
void add_movie(int sockfd, char **cookies, char **JWT_token);
void delete_movie(int sockfd, char **cookies, char **JWT_token);
void update_movie(int sockfd, char **cookies, char **JWT_token);
void get_collections(int sockfd, char **cookies, char **JWT_token);
void get_collection(int sockfd, char **cookies, char **JWT_token);
void add_collection(int sockfd, char **cookies, char **JWT_token);
void delete_collection(int sockfd, char **cookies, char **JWT_token);
void add_movie_to_collection(int sockfd, char **cookies, char **JWT_token);
void delete_movie_from_collection(int sockfd, char **cookies, char **JWT_token);
void logout_user(int sockfd, char **cookies, char **JWT_token);

#endif