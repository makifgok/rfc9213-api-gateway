// rfc_parser.c dosyasý

#include <stdio.h>
#include <stdlib.h>  // malloc ve free için
#include <string.h>
#include "rfc_parser.h" // Kendi baþlýk dosyamýzý ekliyoruz!

// Menüdeki fonksiyonun mutfaktaki tarifi
Request* parse_rfc_string(int id, const char* header_str) {
    
    // 1. Ödevin kriteri olan dinamik bellek tahsisini (malloc) yapýyoruz
    Request* new_request = (Request*)malloc(sizeof(Request));
    
    if (new_request == NULL) {
        printf("Bellek hatasi!\n");
        return NULL;
    }

    new_request->request_id = id;

   // String içinde "u=" kelimesini arýyoruz
    char* u_pos = strstr(header_str, "u=");
    
    if (u_pos != NULL) {
        // u_pos[0] = 'u', u_pos[1] = '=', u_pos[2] ise bizim rakamýmýz (örnek: '5')
        // Karakter olan '5'i, matematiksel 5'e çevirmek için '0' karakterinden çýkarýyoruz
        new_request->urgency = u_pos[2] - '0'; 
    } else {
        new_request->urgency = 3; // Standarda göre u= yoksa varsayýlan 3'tür
    }

    return new_request; // Oluþturduðumuz paketi (pointer'ý) geri döndürüyoruz
}
