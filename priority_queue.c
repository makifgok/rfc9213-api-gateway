#include <stdio.h>
#include <stdlib.h>
#include "priority_queue.h"

// Baþlangýçta kuyruðu oluþturur
PriorityQueue* init_queue(int capacity) {
    PriorityQueue* pq = (PriorityQueue*)malloc(sizeof(PriorityQueue));
    pq->capacity = capacity;
    pq->size = 0;
    // Ýstekleri tutacaðýmýz diziyi bellekte oluþturuyoruz
    pq->array = (Request**)malloc(capacity * sizeof(Request*));
    return pq;
}

// Yardýmcý Fonksiyon: Ýki elemanýn yerini deðiþtirir (Swap)
void swap(Request** a, Request** b) {
    Request* temp = *a;
    *a = *b;
    *b = temp;
}

// Kuyruða Yeni Ýstek Ekleme ve Min-Heap Kurallarýný Ýþletme
void insert(PriorityQueue* pq, Request* req) {
    // 1. ÖDEV KRÝTERÝ: Kapasite dolduysa realloc ile belleði geniþlet
    if (pq->size == pq->capacity) {
        pq->capacity *= 2; // Kapasiteyi 2 katýna çýkar
        pq->array = (Request**)realloc(pq->array, pq->capacity * sizeof(Request*));
        printf("\n[SISTEM] Kapasite doldu! 'realloc' ile yeni kapasite %d yapildi.\n", pq->capacity);
    }

    // 2. Yeni elemaný aðacýn (dizinin) en sonuna ekle
    int i = pq->size;
    pq->array[i] = req;
    pq->size++;

    // 3. HEAPIFY-UP (Yukarý Kaydýrma) Mantýðý
    // Kural: Ebeveynin aciliyeti (urgency) çocuðundan BÜYÜKSE (yani daha az acilse), yer deðiþtir!
    // Ebeveyn formülü: (i - 1) / 2
    while (i != 0 && pq->array[(i - 1) / 2]->urgency > pq->array[i]->urgency) {
        swap(&pq->array[i], &pq->array[(i - 1) / 2]);
        i = (i - 1) / 2; // Kontrole bir üst seviyeden (ebeveynden) devam et
    }
}

// YARDIMCI FONKSIYON: Yukarýdan aþaðýya doðru aðacý dengeler (Heapify-Down)
void heapify_down(PriorityQueue* pq, int index) {
    int smallest = index;       // Baþlangýçta en küçüðü ebeveyn kabul edelim
    int left = 2 * index + 1;   // Sol çocuðun formülü
    int right = 2 * index + 2;  // Sað çocuðun formülü

    // Sol çocuk var mý ve ebeveynden DAHA MI ACÝL (urgency daha mý küçük)?
    if (left < pq->size && pq->array[left]->urgency < pq->array[smallest]->urgency) {
        smallest = left;
    }

    // Sað çocuk var mý ve þu anki en küçükten DAHA MI ACÝL?
    if (right < pq->size && pq->array[right]->urgency < pq->array[smallest]->urgency) {
        smallest = right;
    }

    // Eðer en küçük (en acil) kiþi ebeveyn deðilse, yer deðiþtir ve aþaðý kaymaya devam et
    if (smallest != index) {
        swap(&pq->array[index], &pq->array[smallest]);
        heapify_down(pq, smallest); // Recursive (özyinelemeli) olarak devam et
    }
}

// ANA FONKSIYON: En acil isteði kuyruktan çýkarýr ve teslim eder
Request* extract_min(PriorityQueue* pq) {
    if (pq->size <= 0) {
        return NULL; // Kuyruk boþsa bir þey döndürme
    }
    
    // Eðer kuyrukta sadece 1 eleman varsa, direkt onu ver ve boyutu sýfýrla
    if (pq->size == 1) {
        pq->size--;
        return pq->array[0];
    }

    // 1. En tepedeki (en acil) isteði yedekte tut
    Request* root = pq->array[0];

    // 2. En sondaki elemaný, en tepeye getir ve kuyruk boyutunu küçült
    pq->array[0] = pq->array[pq->size - 1];
    pq->size--;

    // 3. Bozulan aðacý yukarýdan aþaðýya doðru tekrar dengele
    heapify_down(pq, 0);

    return root; // En acil isteði geri döndür
}
