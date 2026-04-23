# RFC 9213 Uyumlu Modüler API Gateway İstek Zamanlayıcısı

Bu proje, **RFC 9213 (Extensible HTTP Priorities)** standartlarını temel alarak geliştirilmiş, modüler mimariye sahip bir **Priority Request Scheduler** (Öncelikli İstek Zamanlayıcısı) simülasyonudur. Sistem, ağdan gelen yoğun HTTP isteklerini öncelik değerlerine göre en verimli şekilde sıralamak ve işlemek için **Min-Heap** veri yapısını kullanır.

## 🚀 Öne Çıkan Özellikler

- **RFC 9213 Uyumluluğu:** HTTP başlıklarındaki `Priority: u=x` parametreleri parse edilerek 0 (En Acil) ile 7 (En Düşük) arasındaki öncelik seviyeleri yönetilir.
- **Min-Heap Algoritması:** İstek ekleme ve en acil isteği çekme işlemleri O(log N) zaman karmaşıklığı ile gerçekleştirilir.
- **Modüler Mimari:** C dilinin sunduğu header/source ayrımı kullanılarak; parser, kuyruk yönetimi ve uygulama mantığı birbirinden izole edilmiştir.
- **Dinamik Bellek Yönetimi:** `malloc`, `realloc` ve `free` fonksiyonları ile bellek sızıntısı (memory leak) olmadan esnek bir kapasite yönetimi sunar.

## 🏗️ Teknik Mimari

Proje, yazılım mühendisliği prensiplerine uygun olarak 3 ana katmana bölünmüştür:

1. **RFC Parser Katmanı (`rfc_parser.h/c`):** Gelen HTTP header stringlerini işleyerek `Request` yapısına dönüştürür.
2. **Priority Queue Katmanı (`priority_queue.h/c`):** Min-Heap algoritmasının (Heapify-Up/Down) ve bellek yönetiminin bulunduğu çekirdek katman.
3. **Main Katmanı (`main.c`):** Sistemin başlatıldığı, simülasyon verilerinin oluşturulduğu ve test edildiği yönetim katmanı.

## 📊 Neden Min-Heap?

Yüksek trafikli API Gateway sistemlerinde sıradan diziler (Array) performans darboğazı yaratır. Bu projede Min-Heap tercih edilme sebepleri:
- **Sırasız Dizi:** En acil isteği bulmak O(N) maliyetlidir.
- **Sıralı Dizi:** Yeni istek eklemek için eleman kaydırmak O(N) maliyetlidir.
- **Min-Heap:** Hem ekleme hem çıkarma işlemleri O(log N) maliyetlidir, bu da sistemi milyonlarca istek altında bile stabil tutar.

## 🛠️ Kurulum ve Çalıştırma

Proje standart C kütüphanelerini kullanmaktadır ve GCC ile kolayca derlenebilir.

1. Depoyu klonlayın:
   ```bash
   git clone https://github.com/makifgok/rfc9213-api-gateway.git 
