#include <stdio.h>
#include <stdlib.h>
#include "rfc_parser.h"
#include "priority_queue.h"

int main() {
    printf("--- API Gateway Baslatildi ---\n\n");

    PriorityQueue* pq = init_queue(2);

    // 4 farklý istek simülasyonu
    Request* req1 = parse_rfc_string(101, "Priority: u=3, i"); 
    Request* req2 = parse_rfc_string(102, "Priority: u=5, i"); 
    Request* req3 = parse_rfc_string(103, "Priority: u=0, i"); // EN ACÝL
    Request* req4 = parse_rfc_string(104, "Priority: u=1, i"); // ÝKÝNCÝ EN ACÝL

    printf("Istekler kuyruga ekleniyor...\n");
    insert(pq, req1);
    insert(pq, req2);
    insert(pq, req3);
    insert(pq, req4); 

    printf("\n--- Istekler Islenmeye Basliyor (Extract Min) ---\n");
    
    // Kuyruk bitene kadar sürekli en acil olaný çek
    Request* current_req = extract_min(pq);
    while (current_req != NULL) {
        printf("ISLENIYOR -> Istek ID: %d | Aciliyet: %d\n", current_req->request_id, current_req->urgency);
        
        // Ýþimiz biten isteðin belleðini temizliyoruz
        free(current_req);
        
        // Sýradaki en acil isteði çek
        current_req = extract_min(pq);
    }

    // Kalan sistem belleðini temizle
    free(pq->array);
    free(pq);

    printf("\n[SISTEM] Tum istekler islendi, kuyruk bos. Gateway kapaniyor.\n");

    return 0;
}
