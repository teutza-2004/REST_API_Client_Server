- am folosit ca schelet de lucru laboratorul 9
- pentru parsarea datelor JSON am folosit parson (cel de pe git-ul dat in enuntul temei) - parson.c/parson.h :
    - json_value_init_object - creaza obiectul JSON
    - json_value_get_object - obtine un pointer catre structura obiectului JSON
    - json_object_set_... - seteaza campurile din obiectul JSON cu valorile date
    - json_serialize_to_string - transformare din JSON in string
    - json_parse_string - transformare din string in JSON
    - json_object_get_... - extrage din obiectul JSON valoarea de la campul dat

buffer.c/buffer.h:
    - nu am modificat nimic fata de laborator

helpers.c/helpers.h:
    - fata de scheletul de laborator am mai adaugat cateva functii ajutatoare
    - message_print: parseaza un JSON si afiseaza textul din campul "message"
    - error_print: parseaza un JSON si afiseaza textul din campul "error"
    - concatenate: concateneaza 2 string-uri (am facut functia asta deoarece voiam sa concatenez si siruri constante si nu merge cu strcat)
    - extract_status_code: extrage din mesaj status code-ul (sar peste partea cu HTTP/1.1, dupa care construiesc cifra cu cifra codul de status)
    - extract_cookie: parseaza un json -> cauta antetul "Set-Cookie" si extrage mesajul pana la primul ';' intalnit (daca nu exista caracterul se returneaza NULL, altfel este returnat cookie-ul)

requests.c/requests.h:
    - in codurile pentru functiile de GET/POST request am adaugat in plus fata de codul de laborator token-ul JWT
    - pentru DELETE am copiat functia de GET si am modificat numele metodei in Step 1
    - pentru PUT am copiat functia de POST si am modificat numele metodei in Step 1

client.c/client.h:
    - in main cat timp pot citi comenzi, in functie de ce am citit apelez functia specifica comenzii
    - inainte de aceasta verificare deschid conexiunea spre server, iar dupa executarea comenzii, o inchid
    - elemente comune toate functiile:
        - am citit datele necesare, conform enuntului temei (sectiunea Clientul)
        - la functia de compute am verificat existenta cookie-urilor, iar pentru parametrul cookies_count am trimis 1 sau 0 in functie de acest lucru
        - am verificat succesul/esecul raspunsului de la server prin intermadiul status code-ului; daca acesta este mai mare ca 300 (toate codurile care ar putea semnala o eroare au valori mai mari ca 300) afisez mesajul erorii cu ajutorul functiei error_print
        - la finalul functiilor am eliberat memoria folosita

    - functiile cu request POST/PUT:
        - inainte de trimiterea cererii spre server, am creat obiectul JSON cu datele specificate in enunt (sectiunea Server API)
        - pentru succes am afisat mesajul primit de la server cu ajutoru functiei message_print

    - functiile cu request GET/DELETE:
        - pentru success parsez raspunsul primit de la server si extrag informatiile necesare pentru afisare


    - pentru functiile de logare/delogare (atat de user cat si de admin) am actualizat cookie-urile (login -> adaugare in cookie, logout -> setergere cookie)