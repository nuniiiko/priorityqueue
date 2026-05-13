

#include <iostream>
#include <string>
#include <map>
using namespace std;


// iş talebi node yapısı (queue yapısı kullanıldı)
// Her iş node olarak saklanıyor. FIFO mantığı ve dinamik öncelik.
struct JobNode {
    int id;             // işin numarası
    string name;          // işin adı
    int duration;           // işin toplam çalışma süresi
    int priority;        // statik öncelik
    int dynamicPriority;        // yaşlanmayla artan dinamik öncelik değeri
    int waitingTime;        // bu işin kuyrukta kaç tur beklediği
    JobNode* next;       // sıradaki iş node'u

    // kurucu ana fonksiyon
    JobNode(int i, string a, int s) { //başlangıç için parametreler ekledim
        id = i;
        name = a;
        duration = s;
        priority= 1;
        dynamicPriority = 1;
        waitingTime = 0;
        next = NULL;
    }
};


// mühendis yapısı structı
// haftanın 7 günü × 24 saat = 168 saatlik çizelge tutuldu.
struct Engineer {
    int id;             //mühendis id si 
    string name;        //isim bilgisi
    bool busy[7][24];   // saatlik çizelge
    int jobCount;       // kaç iş aldığını 

    // Default constructor//boş mühendis oluşturmak için map buna ihtiyaç duyuyor 
    Engineer() { //öncelikli olarak boş nesne oluşturuluyor defaultta 
        id = 0;
        name = "";
        jobCount = 0;
        for(int g = 0; g < 7; g++) //7 gün olduğu için
            for(int s = 0; s < 24; s++) //her günde 24 saat olduğu için tüm saatler taranıyor 
                busy[g][s] = false; //doluluk boşluk kontrolü
    }

    // Parametreli constructor //gerçek mühendis eklemek için 
    Engineer(int i, string ad) {
        id = i;
        name = ad;
        jobCount = 0;
        for(int g = 0; g < 7; g++)
            for(int s = 0; s < 24; s++)
                busy[g][s] = false;
    }
};

//akıllı FİFO + dinamik öncelik sistemi yapısı 

class SmartQueue { //akıllı kuyruk sınıfı oluşturdum //tek yönlü linked list veri yapısı kullandım 
private:  //burda private kullandım çünkü dışardan erişim istemiyorum sistem bütünlüğü bozulmasın diye.
    JobNode* head;                     // Kuyruk başında olan işi gösterir,iş dağıtılırken en önde olan işi gösterir çünkü fifo kullanılıyor.
    JobNode* tail;                      // Kuyruk sonu en son eklenen elemanı tutar
    map<int, Engineer> engineers;    // ıd ver mühendis bilgisine ulaş ,yeni mühendis ekle id üzerinde sakla , map oluşumu // Mühendisleri id ye göre saklayan bir map 
    //iş tatlepleri linked list ile tutuluyor //mühendisler hızlı erişim sağlayan map içinde saklanıyor // Map kullanma sebebi : id nin sırayla gitmesi gerekmiyor,silme ekleme daha kolay .
    int queueSize;   //eleman sayısı , kaç iş olduğu tutuluyor.//kuyruk boyutu private çünkü kuyruk yapısıyla tutarlı kalmasını istedim.
public://main içinde kullanıldığı için public olur .
    SmartQueue() {//linked listin başlangıç pointerlarını null yaptım.
        head = NULL;
        tail = NULL;
        queueSize = 0;
    }//burda map yok çünkü map zaten otomatik boş oluşturuluyor .

    
    //mühendis ekleme fonksiyonu
    
    void addEngineer(int id, string name) {
       engineers[id] = Engineer(id, name);
       cout <<"Engineer added: " << name <<endl;
    }

   
    //iş kuyruğa ekleme //ENQUEUE)
    
    void addJob(int id, string name, int duration) {//id:iş numarası, saat: kaç saat süreceği
        JobNode* newNode = new JobNode(id, name, duration);//yeni bir node oluşturuyor (iş düğümü)

        if(head == NULL) {//kuyruk boş mu kontrolü
            head = tail = newNode;
        } else {
            tail->next = newNode;//fifoya göre ekleme yapıldı
            tail = newNode;//son eklenen iş listenin sonu olur
        }              //eski sonun next pointerına bağlanır ve yeni son olur .
        queueSize++;//her iş eklendikçe kuyruk boyutu 1 arttırıldı
    cout << "Job added: " << name << " (" << duration << " hours)" << endl;  //işin adı ve kaç saat sürdüğü bilgisi.
    }

    
    //iş yaşlandırma (dynamic priority)(aging)
    
    void applyAging() {
        JobNode* current = head;//kuyuruk başından başlanılıyor,gez: geçici gösterme değişkeni(iterator)

        while(current != NULL) {//kuyruğun sonuna kadar tüm düğümlerle döngü kuruluyor.
            current->waitingTime++;//gez için bekleme sayacı 1 artıyor 
            current->dynamicPriority = current->priority + (current->waitingTime / 2);//dinamik öncelik hesaplanılıyor 
            current = current->next;// 2 ye böldüm çünkü her 2 döngüde 1 öncelik kazansın istedim.
        }//dağıtımda en yüksek dinamikten başlanılacak.
    }   //gez->: işe başlangıçta verdiğimiz sabit öncelik yani 1

   //İŞ SİLME(delete kısmı)
    bool removeJob(int id) { //kuyrukta hiç eleman yoksa false döndürüyoruz 
        if (head == NULL) return false; // Boş kuyruk

        // 1) Baş silinmesi
        if (head->id == id) { // kuyruğun ilk elemanı aranan id ise burası çalışacak.
            JobNode* temp = head; //silinecek node u tmp ye alıyoruz yani bellek adresini saklıyoruz .
            head = head->next; //kuyruğun başını bir sonraki elemana kaydırıyoruz , eğer tek elemanlıysa bas artık null oldu.

            // Liste 1 elemanlı ise son da boşalır
            if (head == NULL)
                tail = NULL;  //liste 1 elemansa bas silindikten sonra null oldu .

            delete temp; //bellek geri veriliyor çünkü memory leak olmaması için .
            queueSize--; // eleman silindiği için kuruk boyutu 1 azaldı 
            return true;
        }

        // 2) Ortadan veya sondan silme //once : bir önceki düğüm dedim , simdi:şu an kontrol edilen node olsun dedim .
        JobNode* prev = head;
        JobNode* curr = head->next;

        while (curr != NULL) { //listeyi dolaş boş değil.
            if (curr->id == id) { //id bulunda şimdi burdada iki durum olabilir orta veya son durumu.

                // Sondaysa
                if (curr == tail) {
                    tail = prev; // yeni son eleman once olur 
                    prev->next = curr->next; // NULL olur
                    delete curr;
                    queueSize--;
                    return true; //boyut güncellemesi yapıldı
                    
                }

                // Ortadaysa
                prev->next = curr->next; // önceki node un nextini silinenin nextine bağla , şimdi listeden çıkmış olur .
                delete curr;
                queueSize--;
                return true; // başarılı çıkış
            }

            prev = curr;  
            curr = curr->next; // eşleşme yoksa ileri git 
        }

        return false; // bulunamadı
    }
    //eğer id birden fazla kez varsa fonksiyon ilk bulduğunu siler .

    //AKILLI İŞ DAĞITIMI
    void dispatchJob() {
        if (head == NULL) {
            cout << "Queue is empty.\n";//kuyruk boş kontrolü
            return;
        }

        applyAging(); // Yaşlandırma yapılır
        //FİFO ya göre öncelik kazananların öne gelme fonksiyonu.
        // En yüksek dinamik öncelikli işi bul
        JobNode* current = head; // kuyruk başını işaret ediyor 
        JobNode* selected = head; // kuyruk başını işaret ediyor

        while (current != NULL) { //kuyruğun sonuna kadar hepsini dolaş.
            if (current->dynamicPriority > selected->dynamicPriority)//gezerken bulduğun dinamik daha büyükse yeni seçili iş olur 
                selected = current;//en yüksek öncelikli iş güncellendi
            current= current->next; //bir sonraki işe ilerle
        }

        cout << "\nSelected job: " << selected->name
             << " | Priority=" << selected->dynamicPriority << endl; //aging (yaşlandırma) sonrası yeni öncelik yazdırıldı.

        int assignedEngineerId = -1; //hangi mühendise gidecek belli değil ondan dolayı -1
        int startSlot = -1;//(0-167) aralığından saatten kaç saat olduğunu bilinmiyor ondan dolay -1 

        // Tüm mühendisleri tara
        map<int, Engineer>::iterator it = engineers.begin(); //map sıralı map in en başındaki mühendise gider // referans olarak kullandım pointer değil.
        while (it != engineers.end()) { // mühendisler tek tek kontrol edilir .
            Engineer& m = it->second; // mühendis takvimi alınıyor, pointer kullandım çünkü kopyalamadan çalışmak için.

            for (int sl = 0; sl < 168; sl++) { //sl:starting location.   7x24=168 saat(1 hafta). 168 saat taranıyor 
                bool available = true; 

                for (int d = 0; d < selected->duration; d++) { //d: işin saatleri (0 dan işin süresine kadar )
                    int s = sl + d; // s=sl+d işin programdaki gerçek saat indexini tutuyor 
                    if (s >= 168) { available = false; break; } //hafta saatini aşarsa geçersiz kabul edilecek

                    int day = s / 24; //gün dönüşümü
                    int hour = s % 24; //saat dönüşümü

                    if (m.busy[day][hour]) { //o günün dolu olup olmadığı kontrol ediliyor . mühendis başka işle meşgulse bu başlangıç geçersiz olur 
                        available  = false;
                        break;
                    }
                }

                if (available) {
                    assignedEngineerId = m.id;//mühendis id kaydedildi
                    startSlot = sl;//başlangıç saati sl kaydedildi
                    goto ASSIGN;//dıştaki döngülerden direkt çekildi. break kullanmadım çünkü iki döngü var 
                }
            }

            it++;//eğer bu mühendis uygun değilse bir sonraki mühendise geçiş yaptım .
        }

        cout << "[WARNING] No available engineer found. Job is waiting.\n";
        return;

        // ATAMA BLOĞU 
    ASSIGN://goto ile buraya atlanıldı
        {
            Engineer& assigned = engineers[assignedEngineerId];//tarama sırasında bulunan uygun mühendis id si :atatnanID,&alan: mühedisi alan değişkeni oldu , kopyalanmadı .

            for (int d = 0; d < selected->duration; d++) { //iş kaç saat sürüyorsa mühendis o kadar slot doldurmalı , d 0 dan başlayıp saat-1 e kadar gidiyor .
                int s = startSlot + d;//basslot: işin başlayacağı haftanın saat indexi, d: işin kaçıncı saati
                int day = s / 24;//saatin kaçıncı güne denk geldiği
                int hour = s % 24;//o günün kaçıncı saati belirlemesi
                assigned.busy[day][hour] = true;
            }

            cout << "Job ASSIGNED -> " << assigned.name
                 << " | Start Day=" << startSlot / 24
                 << ", Hour=" << startSlot % 24 << endl;

            assigned.jobCount++; //mühendise atanan iş sayısı arttırıldı.
            removeJob(selected->id);//atama işleminden sonra işi kuyruktan kaldırıyoruz
        }
    }
};


//TEST KISMI

int main() {
    SmartQueue system;

    system.addEngineer(1, "Nurefsan Gokcen Tuysuz");
    system.addEngineer(2, "Esra Celik");
    system.addEngineer(3, "Dilek Kocak");

    system.addJob(101, "Server failure", 4);
    system.addJob(102, "API update", 6);
    system.addJob(103, "Database cleanup", 2);

    system.dispatchJob();
    system.dispatchJob();
    system.dispatchJob();

    return 0;
}
