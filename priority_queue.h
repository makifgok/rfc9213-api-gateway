#ifndef PRIORITY_QUEUE_H
#define PRIORITY_QUEUE_H

#include "rfc_parser.h" // Ýstek (Request) yapýsýný kullanacaðýmýz için dahil ediyoruz

// Min-Heap (Kuyruk) Veri Yapýsý
typedef struct {
    int capacity;    // Dizinin toplam kapasitesi
    int size;        // Þu an içindeki eleman sayýsý
    Request** array; // Request'lerin adreslerini (pointer) tutan dizi
} PriorityQueue;

// Fonksiyon Ýmzalarý
PriorityQueue* init_queue(int capacity);
void insert(PriorityQueue* pq, Request* req);


// Kuyruktan en acil istegi cekip cikarir
Request* extract_min(PriorityQueue* pq);

#endif
