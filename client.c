#include <stdio.h>      /* printf, sprintf */
#include <stdlib.h>     /* exit, atoi, malloc, free */
#include <unistd.h>     /* read, write, close */
#include <string.h>     /* memcpy, memset */
#include <sys/socket.h> /* socket, connect */
#include <netinet/in.h> /* struct sockaddr_in, struct sockaddr */
#include <netdb.h>      /* struct hostent, gethostbyname */
#include <arpa/inet.h>
#include "client.h"
#include "helpers.h"
#include "requests.h"
#include "parson.h"

void login_admin(int sockfd, char **cookies) {
    // citire username si password admin de la tastatura
    char *username = calloc(INPUT_LENGTH, sizeof(char));
    if (!username) {
        error("calloc");
    }
    char *password = calloc(INPUT_LENGTH, sizeof(char));
    if (!password) {
        error("calloc");
    }
    printf("username=");
    scanf("%s", username);
    printf("password=");
    scanf("%s", password);

    // constructie JSON
    JSON_Value *value = json_value_init_object();
    JSON_Object *object = json_value_get_object(value);
    json_object_set_string(object, "username", username);
    json_object_set_string(object, "password", password);
    char *json_string = json_serialize_to_string(value);

    // send POST + recieve de la server
    char *message;
    char *response;
    message = compute_post_request(HOST, ADMIN_PATH "login", CONTENT_TYPE, json_string, 1, NULL, 0, NULL);
    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);
    
    if (extract_status_code(response) > 300) {
        error_print(response);
    } else {
        message_print(response);
    }
    
    // extract cookie + adaugare in lista
    cookies[0] = extract_cookie(response);

    // eliberare memorie
    free(username);
    free(password);
    json_free_serialized_string(json_string);
    json_value_free(value);
    free(message);
    free(response);
}

void add_user(int sockfd, char **cookies) {
    // citire username si password user de la tastatura
    char *username = calloc(INPUT_LENGTH, sizeof(char));
    if (!username) {
        error("calloc");
    }
    char *password = calloc(INPUT_LENGTH, sizeof(char));
    if (!password) {
        error("calloc");
    }
    char c; // pt citire '\n' inainte de username

    scanf("%c", &c);
    printf("username=");
    fgets(username, INPUT_LENGTH, stdin);
    username[strlen(username) - 1] = '\0';
    printf("password=");
    fgets(password, INPUT_LENGTH, stdin);
    password[strlen(password) - 1] = '\0';

    // eroare pentru spatii in nume
    if (strchr(username, ' ') != NULL) {
        printf("ERROR: Invalid username\n");
        return;
    }

    // constructie JSON
    JSON_Value *value = json_value_init_object();
    JSON_Object *object = json_value_get_object(value);
    json_object_set_string(object, "username", username);
    json_object_set_string(object, "password", password);
    char *json_string = json_serialize_to_string(value);

    // send POST + recieve de la server
    char *message;
    char *response;
    message = compute_post_request(HOST, ADMIN_PATH "users", CONTENT_TYPE, json_string, 1, cookies, (cookies[0]? 1 : 0), NULL);
    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);

    if (extract_status_code(response) > 300) {
        error_print(response);
    } else {
        char *json = strstr(response, "{");

        // parsare JSON pentru afisare
        JSON_Value *response_value = json_parse_string(json);
        JSON_Object *response_object = json_value_get_object(response_value);
        const char *msg = json_object_get_string(response_object, "message");
        const char *usr = json_object_get_string(response_object, "username");

        printf("SUCCES: %s with username %s\n", msg, usr);

        json_value_free(response_value);
    }

    // eliberare memorie
    free(username);
    free(password);
    json_free_serialized_string(json_string);
    json_value_free(value);
    free(message);
    free(response);
}

void get_users(int sockfd, char **cookies) {
    // send GET + recieve de la server
    char *message;
    char *response;
    message = compute_get_request(HOST, ADMIN_PATH "users", NULL, cookies, (cookies[0]? 1 : 0), NULL);
    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);

    if (extract_status_code(response) > 300) {
        error_print(response);
    } else {
        char *json = strstr(response, "{");

        // parsare JSON pentru afisare
        JSON_Value *value = json_parse_string(json);
        JSON_Object *object = json_value_get_object(value);
        JSON_Array *users = json_object_get_array(object, "users");

        printf("SUCCES: The users are:\n");
        for (int i = 0; i < json_array_get_count(users); i++) {
            JSON_Object *user = json_array_get_object(users, i);
            const char *username = json_object_get_string(user, "username");
            const char *password = json_object_get_string(user, "password");
            const int id = json_object_get_number(user, "id");

            printf("#%d %s:%s\n", id, username, password);
        }

        json_value_free(value);
    }

    // eliberare memorie
    free(message);
    free(response);
}

void delete_user(int sockfd, char **cookies) {
    // citire username user de la tastatura
    char *username = calloc(INPUT_LENGTH, sizeof(char));
    if (!username) {
        error("calloc");
    }
    printf("username=");
    scanf("%s", username);

    // send DELETE + recieve de la server
    char *message;
    char *response;
    char *path = concatenate(ADMIN_PATH "users/", username);
    message = compute_delete_request(HOST, path, NULL, cookies, (cookies[0]? 1 : 0), NULL);
    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);
    
    if (extract_status_code(response) > 300) {
        error_print(response);
    } else {
        message_print(response);
    }

    // eliberare memorie
    free(username);
    free(path);
    free(message);
    free(response);
}

void logout_admin(int sockfd, char **cookies) {
    // send GET + recieve de la server
    char *message;
    char *response;
    message = compute_get_request(HOST, ADMIN_PATH "logout", NULL, cookies, (cookies[0]? 1 : 0), NULL);
    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);
    
    if (extract_status_code(response) > 300) {
        error_print(response);
    } else {
        message_print(response);

        // reset cookie
        free(cookies[0]);
        cookies[0] = NULL;
    }

    // eliberare memorie
    free(message);
    free(response);
}

void login_user(int sockfd, char **cookies) {
    // citire admin_username, username si password user de la tastatura
    char *admin_username = calloc(INPUT_LENGTH, sizeof(char));
    if (!admin_username) {
        error("calloc");
    }
    char *username = calloc(INPUT_LENGTH, sizeof(char));
    if (!username) {
        error("calloc");
    }
    char *password = calloc(INPUT_LENGTH, sizeof(char));
    if (!password) {
        error("calloc");
    }

    printf("admin_username=");
    scanf("%s", admin_username);
    printf("username=");
    scanf("%s", username);
    printf("password=");
    scanf("%s", password);

    // constructie JSON
    JSON_Value *value = json_value_init_object();
    JSON_Object *object = json_value_get_object(value);
    json_object_set_string(object, "admin_username", admin_username);
    json_object_set_string(object, "username", username);
    json_object_set_string(object, "password", password);
    char *json_string = json_serialize_to_string(value);

    // send POST + recieve de la server
    char *message;
    char *response;
    message = compute_post_request(HOST, USER_PATH "login", CONTENT_TYPE, json_string, 1, cookies, (cookies[0]? 1 : 0), NULL);
    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);
    
    if (extract_status_code(response) > 300) {
        error_print(response);
    } else {
        message_print(response);
    }

    // extract cookie + adaugare in lista
    cookies[0] = extract_cookie(response);

    // eliberare memorie
    free(admin_username);
    free(username);
    free(password);
    json_free_serialized_string(json_string);
    json_value_free(value);
    free(message);
    free(response);
}

void get_access(int sockfd, char **cookies, char **JWT_token) {
    // send GET + recieve de la server
    char *message;
    char *response;
    message = compute_get_request(HOST, LIBRARY_PATH "access", NULL, cookies, (cookies[0]? 1 : 0), NULL);
    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);
    
    if (extract_status_code(response) > 300) {
        error_print(response);
    } else {
        char *json = strstr(response, "{");

        // parsare JSON pentru afisare
        JSON_Value *value = json_parse_string(json);
        JSON_Object *object = json_value_get_object(value);
        const char *token = json_object_get_string(object, "token");
        *JWT_token = strdup(token); 

        printf("SUCCES: Recieved JWT token-%s\n", token);

        json_value_free(value);
    }

    // eliberare memorie
    free(message);
    free(response);
}

void get_movies(int sockfd, char **cookies, char **JWT_token) {
    // send GET + recieve de la server
    char *message;
    char *response;
    message = compute_get_request(HOST, LIBRARY_PATH "movies", NULL, cookies, (cookies[0]? 1 : 0), *JWT_token);
    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);
   
    if (extract_status_code(response) > 300) {
        error_print(response);
    } else {
        char *json = strstr(response, "{");

        // parsare JSON pentru afisare
        JSON_Value *value = json_parse_string(json);
        JSON_Object *object = json_value_get_object(value);
        JSON_Array *movies = json_object_get_array(object, "movies");

        printf("SUCCES: The movies are:\n");
        for (int i = 0; i < json_array_get_count(movies); i++) {
            JSON_Object *movie = json_array_get_object(movies, i);
            const int id = json_object_get_number(movie, "id");
            const char *title = json_object_get_string(movie, "title");

            printf("#%d %s\n", id, title);
        }

        json_value_free(value);
    }

    // eliberare memorie
    free(message);
    free(response);
}

void get_movie(int sockfd, char **cookies, char **JWT_token) {
    // citire id film de la tastatura
    char *id = calloc(INPUT_LENGTH, sizeof(char));
    if (!id) {
        error("calloc");
    }

    printf("id=");
    scanf("%s", id);

    // send GET + recieve de la server
    char *message;
    char *response;
    char *path = concatenate(LIBRARY_PATH "movies/", id);
    message = compute_get_request(HOST, path, NULL, cookies, (cookies[0]? 1 : 0), *JWT_token);
    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);
    
    if (extract_status_code(response) > 300) {
        error_print(response);
    } else {
        char *json = strstr(response, "{");

        // parsare JSON pentru afisare
        JSON_Value *value = json_parse_string(json);
        JSON_Object *object = json_value_get_object(value);
        const char *title = json_object_get_string(object, "title");
        const int year = json_object_get_number(object, "year");
        const char *description = json_object_get_string(object, "description");
        const char* rating = json_object_get_string(object, "rating");

        printf("SUCCES: The movie details are:\ntitle: %s\nyear: %d\ndescription: %s\nrating: %.1f\n", title, year, description, atof(rating));

        json_value_free(value);
    }

    // eliberare memorie
    free(id);
    free(path);
    free(message);
    free(response);
}

void add_movie(int sockfd, char **cookies, char **JWT_token) {
    // citire title, year, description si rating film de la tastatura
    char *title = calloc(INPUT_LENGTH, sizeof(char));
    if (!title) {
        error("calloc");
    }
    char *description = calloc(INPUT_LENGTH, sizeof(char));
    if (!description) {
        error("calloc");
    }
    int year;
    float rating;
    char c; // pt citire '\n' inainte de title si description

    scanf("%c", &c);
    printf("title=");
    fgets(title, INPUT_LENGTH, stdin);
    title[strlen(title) - 1] = '\0';
    printf("year=");
    scanf("%d", &year);
    scanf("%c", &c);
    printf("description=");
    fgets(description, INPUT_LENGTH, stdin);
    description[strlen(description) - 1] = '\0';
    printf("rating=");
    scanf("%f", &rating);

    // constructie JSON
    JSON_Value *value = json_value_init_object();
    JSON_Object *object = json_value_get_object(value);
    json_object_set_string(object, "title", title);
    json_object_set_number(object, "year", year);
    json_object_set_string(object, "description", description);
    json_object_set_number(object, "rating", rating);
    char *json_string = json_serialize_to_string(value);

    // send POST + recieve de la server
    char *message;
    char *response;
    message = compute_post_request(HOST, LIBRARY_PATH "movies", CONTENT_TYPE, json_string, 1, cookies, (cookies[0]? 1 : 0), *JWT_token);
    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);
    
    if (extract_status_code(response) > 300) {
        error_print(response);
    } else {
        printf("SUCCESS: Movie added in library\n");
    }

    // eliberare memorie
    free(title);
    free(description);
    json_free_serialized_string(json_string);
    json_value_free(value);
    free(message);
    free(response);
}

void delete_movie(int sockfd, char **cookies, char **JWT_token) {
    // citire id film de la tastatura
    char *id = calloc(INPUT_LENGTH, sizeof(char));
    if (!id) {
        error("calloc");
    }
    printf("id=");
    scanf("%s", id);

    // send DELETE + recieve de la server
    char *message;
    char *response;
    char *path = concatenate(LIBRARY_PATH "movies/", id);
    message = compute_delete_request(HOST, path, NULL, cookies, (cookies[0]? 1 : 0), *JWT_token);
    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);
    
    if (extract_status_code(response) > 300) {
        error_print(response);
    } else {
        message_print(response);
    }

    // eliberare memorie
    free(id);
    free(path);
    free(message);
    free(response);
}

void update_movie(int sockfd, char **cookies, char **JWT_token) {
    // citire id, title, year, description si rating film de la tastatura
    char *id = calloc(INPUT_LENGTH, sizeof(char));
    if (!id) {
        error("calloc");
    }
    char *title = calloc(INPUT_LENGTH, sizeof(char));
    if (!title) {
        error("calloc");
    }
    char *description = calloc(INPUT_LENGTH, sizeof(char));
    if (!description) {
        error("calloc");
    }
    int year;
    float rating;
    char c; // pt citire '\n' inainte de title si description

    printf("id=");
    scanf("%s", id);
    scanf("%c", &c);
    printf("title=");
    fgets(title, INPUT_LENGTH, stdin);
    title[strlen(title) - 1] = '\0';
    printf("year=");
    scanf("%d", &year);
    scanf("%c", &c);
    printf("description=");
    fgets(description, INPUT_LENGTH, stdin);
    description[strlen(description) - 1] = '\0';
    printf("rating=");
    scanf("%f", &rating);

    // constructie JSON
    JSON_Value *value = json_value_init_object();
    JSON_Object *object = json_value_get_object(value);
    json_object_set_string(object, "title", title);
    json_object_set_number(object, "year", year);
    json_object_set_string(object, "description", description);
    json_object_set_number(object, "rating", rating);
    char *json_string = json_serialize_to_string(value);

    // send PUT + recieve de la server
    char *message;
    char *response;
    char *path = concatenate(LIBRARY_PATH "movies/", id);
    message = compute_put_request(HOST, path, CONTENT_TYPE, json_string, 1, cookies, (cookies[0]? 1 : 0), *JWT_token);
    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);
    
    if (extract_status_code(response) > 300) {
        error_print(response);
    } else {
        printf("SUCCESS: Movie updated in library\n");
    }

    // eliberare memorie
    free(id);
    free(title);
    free(description);
    json_free_serialized_string(json_string);
    json_value_free(value);
    free(message);
    free(response);
}

void get_collections(int sockfd, char **cookies, char **JWT_token) {
    // send GET + recieve de la server
    char *message;
    char *response;
    message = compute_get_request(HOST, LIBRARY_PATH "collections", NULL, cookies, (cookies[0]? 1 : 0), *JWT_token);
    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);
    
    if (extract_status_code(response) > 300) {
        error_print(response);
    } else {
        char *json = strstr(response, "{");

        // parsare JSON pentru afisare
        JSON_Value *value = json_parse_string(json);
        JSON_Object *object = json_value_get_object(value);
        JSON_Array *collections = json_object_get_array(object, "collections");

        printf("SUCCES: The collections are:\n");
        for (int i = 0; i < json_array_get_count(collections); i++) {
            JSON_Object *collection = json_array_get_object(collections, i);
            const int id = json_object_get_number(collection, "id");
            const char *title = json_object_get_string(collection, "title");

            printf("#%d %s\n", id, title);
        }

        json_value_free(value);
    }

    // eliberare memorie
    free(message);
    free(response);
}

void get_collection(int sockfd, char **cookies, char **JWT_token) {
    // citire id colectie de la tastatura
    char *id = calloc(INPUT_LENGTH, sizeof(char));
    if (!id) {
        error("calloc");
    }

    printf("id=");
    scanf("%s", id);

    // send GET + recieve de la server
    char *message;
    char *response;
    char *path = concatenate(LIBRARY_PATH "collections/", id);
    message = compute_get_request(HOST, path, NULL, cookies, (cookies[0]? 1 : 0), *JWT_token);
    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);

    if (extract_status_code(response) > 300) {
        error_print(response);
    } else {
        char *json = strstr(response, "{");

        // parsare JSON
        JSON_Value *value = json_parse_string(json);
        JSON_Object *object = json_value_get_object(value);
        const char *title = json_object_get_string(object, "title");
        const char *owner = json_object_get_string(object, "owner");

        printf("SUCCES: The collection details are:\ntitle: %s\nowner: %s\n", title, owner);

        JSON_Array *movies = json_object_get_array(object, "movies");
        int num_movies = json_array_get_count(movies);
        for (int i = 0; i < num_movies; i++) {
            JSON_Object *movie = json_array_get_object(movies, i);
            const int movie_id = json_object_get_number(movie, "id");
            const char *movie_title = json_object_get_string(movie, "title");

            printf("#%d: %s\n", movie_id, movie_title);
        }

        json_value_free(value);
    }

    // eliberare memorie
    free(id);
    free(path);
    free(message);
    free(response);
}

void add_collection(int sockfd, char **cookies, char **JWT_token) {
    // citire title, num_movies si movie_ids pentru colectie de la tastatura
    char *title = calloc(INPUT_LENGTH, sizeof(char));
    if (!title) {
        error("calloc");
    }
    int num_movies;
    char c; // pt citire '\n' inainte de title

    scanf("%c", &c);
    printf("title=");
    fgets(title, INPUT_LENGTH, stdin);
    title[strlen(title) - 1] = '\0';
    printf("num_movies=");
    scanf("%d", &num_movies);

    int *movie_id = calloc(num_movies, sizeof(int));
    if (!movie_id) {
        error("calloc");
    }
    for (int i = 0; i < num_movies; i++) {
        printf("movie_id[%d]=", i);
        scanf("%d", movie_id + i);
    }

    // constructie JSON
    JSON_Value *value = json_value_init_object();
    JSON_Object *object = json_value_get_object(value);
    json_object_set_string(object, "title", title);

    char *json_string = json_serialize_to_string(value);

    // send POST + recieve de la server
    char *message;
    char *response;
    message = compute_post_request(HOST, LIBRARY_PATH "collections", CONTENT_TYPE, json_string, 1, cookies, (cookies[0]? 1 : 0), *JWT_token);
    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);
    
    if (extract_status_code(response) > 300) {
        error_print(response);
    } else {
        char *json = strstr(response, "{");

        // parsare JSON pentru extragere id_colectie
        // pentru cererea de adaugare film la colectie
        JSON_Value *value = json_parse_string(json);
        JSON_Object *object = json_value_get_object(value);
        const int id = json_object_get_number(object, "id");

        for (int i = 0; i < num_movies; i++) {
            JSON_Object *movie_object = json_value_get_object(value);
            json_object_set_number(movie_object, "id", movie_id[i]);

            json_string = json_serialize_to_string(value);

            // send POST + recieve de la server
            char string_id[10];
            sprintf(string_id, "%d", id);
            char *path = concatenate(LIBRARY_PATH "collections/", string_id);
            path = concatenate(path, "/movies");
            message = compute_post_request(HOST, path, CONTENT_TYPE, json_string, 1, cookies, (cookies[0]? 1 : 0), *JWT_token);
            send_to_server(sockfd, message);
            response = receive_from_server(sockfd);

            if (extract_status_code(response) > 300) {
                error_print(response);

                // eliberare memorie
                free(title);
                free(path);
                json_free_serialized_string(json_string);
                json_value_free(value);
                free(message);
                free(response);
                return;
            }
            free(path);
        }
        printf("SUCCESS: Collection added in library\n");
    }

    // eliberare memorie
    free(title);
    json_free_serialized_string(json_string);
    json_value_free(value);
    free(message);
    free(response);
}

void delete_collection(int sockfd, char **cookies, char **JWT_token) {
    // citire id colectie de la tastatura
    char *id = calloc(INPUT_LENGTH, sizeof(char));
    if (!id) {
        error("calloc");
    }
    printf("id=");
    scanf("%s", id);

    // send DELETE + recieve de la server
    char *message;
    char *response;
    char *path = concatenate(LIBRARY_PATH "collections/", id);
    message = compute_delete_request(HOST, path, NULL, cookies, (cookies[0]? 1 : 0), *JWT_token);
    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);
    
    if (extract_status_code(response) > 300) {
        error_print(response);
    } else {
        message_print(response);
    }

    // eliberare memorie
    free(id);
    free(path);
    free(message);
    free(response);
}

void add_movie_to_collection(int sockfd, char **cookies, char **JWT_token) {
    // citire collection_id si movie_id de la tastatura
    int collection_id, movie_id;
    printf("collection_id=");
    scanf("%d", &collection_id);
    printf("movie_id=");
    scanf("%d", &movie_id);

    // constructie JSON
    JSON_Value *value = json_value_init_object();
    JSON_Object *object = json_value_get_object(value);
    json_object_set_number(object, "id", movie_id);
    char *json_string = json_serialize_to_string(value);

    // send POST + recieve de la server
    char *message;
    char *response;
    char string_collection_id[10];
    sprintf(string_collection_id, "%d", collection_id);
    char *path = concatenate(LIBRARY_PATH "collections/", string_collection_id);
    path = concatenate(path, "/movies");
    message = compute_post_request(HOST, path, CONTENT_TYPE, json_string, 1, cookies, (cookies[0]? 1 : 0), *JWT_token);
    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);
    
    if (extract_status_code(response) > 300) {
        error_print(response);
    } else {
        printf("SUCCESS: Movie added in collection\n");
    }

    // eliberare memorie
    json_free_serialized_string(json_string);
    json_value_free(value);
    free(message);
    free(response);
}

void delete_movie_from_collection(int sockfd, char **cookies, char **JWT_token) {
    // citire collection_id si movie_id de la tastatura
    int collection_id, movie_id;
    printf("collection_id=");
    scanf("%d", &collection_id);
    printf("movie_id=");
    scanf("%d", &movie_id);

    // send DELETE + recieve de la server
    char *message;
    char *response;
    char string_id[10];
    sprintf(string_id, "%d", collection_id); // transform collection_id in string
    char *path = concatenate(LIBRARY_PATH "collections/", string_id);
    path = concatenate(path, "/movies/");
    sprintf(string_id, "%d", movie_id); // transform movie_id in string
    path = concatenate(path, string_id);
    message = compute_delete_request(HOST, path, NULL, cookies, (cookies[0]? 1 : 0), *JWT_token);
    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);
    
    if (extract_status_code(response) > 300) {
        error_print(response);
    } else {
        message_print(response);
    }

    // eliberare memorie
    free(message);
    free(response);
}

void logout_user(int sockfd, char **cookies, char **JWT_token) {
    // send GET + recieve de la server
    char *message;
    char *response;
    message = compute_get_request(HOST, USER_PATH "logout", NULL, cookies, (cookies[0]? 1 : 0), NULL);
    send_to_server(sockfd, message);
    response = receive_from_server(sockfd);
    
    if (extract_status_code(response) > 300) {
        error_print(response);
    } else {
        message_print(response);

        // reset cookie
        free(cookies[0]);
        cookies[0] = NULL;

        // reset token
        if (*JWT_token != NULL) {
            free(*JWT_token);
            *JWT_token = NULL;
        }
        
    }

    // eliberare memorie
    free(message);
    free(response);
}

int main(int argc, char *argv[])
{
    char *cookies[1];
    char *JWT_token = NULL;

    char *cmd = calloc(CMD_MAX_LEN, sizeof(char));
    if (!cmd) {
        perror("calloc");
        exit(1);
    }

    while (scanf("%s", cmd)) {
        // deschidere conexiune spre server
        int sockfd;
        sockfd = open_connection(HOST, PORT, AF_INET, SOCK_STREAM, 0);

        if (strcmp(cmd, "login_admin") == 0) {
            login_admin(sockfd, cookies);
        } else if (strcmp(cmd, "add_user") == 0) {
            add_user(sockfd, cookies);
        } else if (strcmp(cmd, "get_users") == 0) {
            get_users(sockfd, cookies);
        } else if (strcmp(cmd, "delete_user") == 0) {
            delete_user(sockfd, cookies);
        } else if (strcmp(cmd, "logout_admin") == 0) {
            logout_admin(sockfd, cookies);
        } else if (strcmp(cmd, "login") == 0) {
            login_user(sockfd, cookies);
        } else if (strcmp(cmd, "get_access") == 0) {
            get_access(sockfd, cookies, &JWT_token);
        } else if (strcmp(cmd, "get_movies") == 0) {
            get_movies(sockfd, cookies, &JWT_token);
        } else if (strcmp(cmd, "get_movie") == 0) {
            get_movie(sockfd, cookies, &JWT_token);
        } else if (strcmp(cmd, "add_movie") == 0) {
            add_movie(sockfd, cookies, &JWT_token);
        } else if (strcmp(cmd, "delete_movie") == 0) {
            delete_movie(sockfd, cookies, &JWT_token);
        } else if (strcmp(cmd, "update_movie") == 0) {
            update_movie(sockfd, cookies, &JWT_token);
        } else if (strcmp(cmd, "get_collections") == 0) {
            get_collections(sockfd, cookies, &JWT_token);
        } else if (strcmp(cmd, "get_collection") == 0) {
            get_collection(sockfd, cookies, &JWT_token);
        } else if (strcmp(cmd, "add_collection") == 0) {
            add_collection(sockfd, cookies, &JWT_token);
        } else if (strcmp(cmd, "delete_collection") == 0) {
            delete_collection(sockfd, cookies, &JWT_token);
        } else if (strcmp(cmd, "add_movie_to_collection") == 0) {
            add_movie_to_collection(sockfd, cookies, &JWT_token);
        } else if (strcmp(cmd, "delete_movie_from_collection") == 0) {
            delete_movie_from_collection(sockfd, cookies, &JWT_token);
        } else if (strcmp(cmd, "logout") == 0) {
            logout_user(sockfd, cookies, &JWT_token);
        } else if (strcmp(cmd, "exit") == 0) {
            exit(0);
        } else {
            printf("Wrong command! Try again.\n");
        }

        // inchidere conexiune server
        close_connection(sockfd);
    }

    // eliberare memorie
    free(cmd);

    return 0;
}
