// rfc_parser.h dosyasý

// Include Guard (Baþlýk Korumasý): Bu dosyanýn projede yanlýþlýkla 
// iki kere dahil edilmesini engeller. Her .h dosyasýnda olmalýdýr.
#ifndef RFC_PARSER_H
#define RFC_PARSER_H

// RFC 9213 standardýna göre bir isteði tutacak veri yapýmýz
typedef struct {
    int request_id;
    int urgency;     // 0 (En acil) ile 7 (En düþük) arasý
    // Ýleride buraya IP adresi veya timestamp eklenebilir
} Request;

// Fonksiyonumuzun menüdeki adý (Ýmza)
// Dýþarýdan bir string alacak ve bize bellekte oluþturduðu Request'in adresini (pointer) verecek.
Request* parse_rfc_string(int id, const char* header_str);

#endif
