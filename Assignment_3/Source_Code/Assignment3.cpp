#include <iostream>
#include <string>
#include <ctime>
using namespace std;

const string STUDENT = "Saifullah";
const string ROLL = "F240958";
const int RR = 58, T = 5, U = 8;
const int N = 8 + (RR % 5); // 11 records

struct Record {
    string id, name, book;
    int priority;
};

Record makeRecord(int k) {
    Record r;
    r.id = "58";
    if (k < 10) r.id += "0";
    r.id += to_string(k);
    string names[11] = {"Saifullah","Ayesha Khan","Usman Ali","Hina Shah","Bilal Ahmed",
        "Maryam Noor","Hamza Iqbal","Zara Malik","Daniyal Khan","Fatima Raza","Ahmad Hassan"};
    string books[11] = {"Data Structures","C++ Programming","Database Systems","Computer Networks",
        "Operating Systems","Software Engineering","Algorithms","Web Engineering","Computer Architecture",
        "Discrete Mathematics","Artificial Intelligence"};
    r.name = names[k-1]; r.book = books[k-1];
    r.priority = ((k * (U + 2) + T) % 3) + 1;
    return r;
}
void banner() {
    time_t now=time(0); tm *lt=localtime(&now);
    cout << "========================================================\n"
         << "             DATA STRUCTURES AND ALGORITHMS\n"
         << "                    ASSIGNMENT 3\n"
         << "Student Name : " << STUDENT << "\nRoll Number  : " << ROLL << "\n"
         << "Date         : " << (lt?asctime(lt):"Unavailable") 
         << "========================================================\n";
}
void show(const Record&r) {
    cout << "[" << r.id << "] " << r.name << " | " << r.book << " | P" << r.priority;
}
struct QNode { Record data; QNode* next; QNode(Record r):data(r),next(nullptr){} };
class Queue {
    QNode *frontPtr,*rearPtr; int count;
public:
    Queue():frontPtr(nullptr),rearPtr(nullptr),count(0){}
    bool isEmpty(){return frontPtr==nullptr;}
    void enqueue(Record r){QNode*n=new QNode(r); if(!rearPtr)frontPtr=rearPtr=n;else{rearPtr->next=n;rearPtr=n;}count++;}
    bool dequeue(){if(isEmpty())return false;QNode*t=frontPtr;frontPtr=frontPtr->next;if(!frontPtr)rearPtr=nullptr;delete t;count--;return true;}
    void front(){if(isEmpty())cout<<"Queue is empty\n";else show(frontPtr->data),cout<<"\n";}
    void display(){if(isEmpty()){cout<<"Queue is empty\n";return;}for(QNode*p=frontPtr;p;p=p->next){show(p->data);cout<<"\n";}}
    void status(){cout<<"Front: ";if(frontPtr)show(frontPtr->data);else cout<<"None";cout<<"\nRear: ";if(rearPtr)show(rearPtr->data);else cout<<"None";cout<<"\nSize: "<<count<<"\n";}
};
class PriorityQueue {
    QNode* head;
public:
    PriorityQueue():head(nullptr){}
    void insert(Record r){QNode*n=new QNode(r);if(!head||r.priority<head->data.priority){n->next=head;head=n;return;}QNode*p=head;while(p->next&&p->next->data.priority<=r.priority)p=p->next;n->next=p->next;p->next=n;}
    bool remove(){if(!head)return false;QNode*t=head;head=head->next;delete t;return true;}
    void display(){if(!head){cout<<"Empty\n";return;}for(QNode*p=head;p;p=p->next){show(p->data);cout<<"\n";}}
};
struct DNode{Record data;DNode*prev,*next;DNode(Record r):data(r),prev(nullptr),next(nullptr){}};
class Deque {
    DNode *f,*b;
public:
    Deque():f(nullptr),b(nullptr){}
    void insertFront(Record r){DNode*n=new DNode(r);n->next=f;if(f)f->prev=n;else b=n;f=n;}
    void insertRear(Record r){DNode*n=new DNode(r);n->prev=b;if(b)b->next=n;else f=n;b=n;}
    bool deleteFront(){if(!f)return false;DNode*t=f;f=f->next;if(f)f->prev=nullptr;else b=nullptr;delete t;return true;}
    bool deleteRear(){if(!b)return false;DNode*t=b;b=b->prev;if(b)b->next=nullptr;else f=nullptr;delete t;return true;}
    void display(){for(DNode*p=f;p;p=p->next){show(p->data);cout<<"\n";}}
};
int linearSearch(Record a[],string id){int c=0;for(int i=0;i<N;i++){c++;if(a[i].id==id){cout<<"Found at index "<<i<<", comparisons "<<c<<"\n";return c;}}cout<<"Not found, comparisons "<<c<<"\n";return c;}
void sortRecords(Record a[]){for(int i=0;i<N-1;i++)for(int j=0;j<N-1-i;j++)if(a[j].id>a[j+1].id){Record t=a[j];a[j]=a[j+1];a[j+1]=t;}}
int binarySearch(Record a[],string id){int lo=0,hi=N-1,c=0;while(lo<=hi){int mid=(lo+hi)/2;c++;cout<<"low="<<lo<<" mid="<<mid<<" high="<<hi<<"\n";if(a[mid].id==id){cout<<"Found, comparisons "<<c<<"\n";return c;}if(a[mid].id<id)lo=mid+1;else hi=mid-1;}cout<<"Not found, comparisons "<<c<<"\n";return c;}
int main(){
    banner(); Record records[N]; for(int i=1;i<=N;i++)records[i-1]=makeRecord(i);
    cout<<"\nPERSONALIZED DATA: RR=58 T=5 U=8 N="<<N<<"\n";
    cout<<"\nPART 1: FIFO QUEUE\n";Queue q;for(auto &r:records)q.enqueue(r);q.display();
    for(int i=0;i<3;i++){cout<<"Dequeue operation "<<i+1<<": ";q.dequeue();q.status();}
    cout<<"Empty-queue test (after removing remaining records):\n";while(q.dequeue()){}cout<<(q.dequeue()?"Removed":"Cannot dequeue: queue empty")<<"\n";
    cout<<"\nPART 2: PRIORITY QUEUE (stable for equal priorities)\n";PriorityQueue pq;
    for(auto&r:records){pq.insert(r);cout<<"After insertion "<<r.id<<":\n";pq.display();}
    cout<<"Serving order:\n";while(pq.remove())cout<<"Served one record; remaining:\n",pq.display();
    cout<<"\nPART 3: DEQUE\n";Deque dq;for(auto&r:records)dq.insertRear(r);cout<<"Original records:\n";dq.display();
    Record vip={"5899","VIP Student","Reserved Reference Book",1};dq.insertFront(vip);cout<<"After VIP at front:\n";dq.display();
    dq.deleteRear();cout<<"After deleting rear:\n";dq.display();dq.insertFront(records[0]);dq.insertRear(records[1]);dq.deleteFront();dq.deleteRear();cout<<"After both-end operations:\n";dq.display();
    cout<<"\nPART 4: LINEAR SEARCH\n";string existing="58";int idx=(RR%N)+1;if(idx<10)existing+="0";existing+=to_string(idx);
    string missing="5800";cout<<"Existing ID "<<existing<<": ";linearSearch(records,existing);cout<<"Missing ID "<<missing<<": ";linearSearch(records,missing);
    sortRecords(records);cout<<"\nBINARY SEARCH on sorted array\n";cout<<"Existing ID "<<existing<<":\n";binarySearch(records,existing);cout<<"Missing ID "<<missing<<":\n";binarySearch(records,missing);
    return 0;
}