#include <iostream>
#include <string>
using namespace std;
const string PENDING = "PENDING";
const string QUEUED = "QUEUED";
const string COMPLETED = "COMPLETED";
struct Restaurant{
    int orderId;
    string custName;
    string menuName;
    int quantity;
    int unitPrice;
    string status;
    int totalPrice;
    Restaurant* next;
};
struct QueueNode{
    Restaurant data;
    QueueNode* next;
};
struct Queue {
    QueueNode* front;
    QueueNode* rear;
};
struct StackNode {
    Restaurant data;
    StackNode* next;
};
struct Stack {
    StackNode* top;
};

// GENERATOR ID
int uniqueId(Restaurant* head){
    Restaurant* curr = head;
    int ID = 100;
    while(curr != nullptr){
        if(curr->orderId > ID){
            ID = curr->orderId;
        }
        curr = curr->next;
    }
    return ID + 1;
}

// MENAMBAHKAN PESANAN BARU
bool FR01(Restaurant* &head, Restaurant* &tail, int orderId,string custName ,string menuName, int quantity, int unitPrice, int totalPrice){
  
    // CEK ORDER ID KEMBAR
    Restaurant* curr = head;
    while(curr != nullptr){
        if(curr->orderId == orderId){
            return false;
        }
        curr = curr->next;
    }

    // MEMBUAT NODE BARU
    Restaurant* newNode = new Restaurant;
    newNode->orderId = orderId;
    newNode->custName = custName;
    newNode->menuName = menuName;
    newNode->quantity = quantity;
    newNode->unitPrice = unitPrice;
    newNode->totalPrice = totalPrice;
    newNode->status = PENDING;
    newNode->next = nullptr;
    if(head == nullptr){
        head = newNode;
        tail = newNode;
    }else{
        tail->next = newNode;
        tail = newNode;
    }
    return true;

}

// MENAMPILKAN SEMUA PESANAN
void FR02(Restaurant* head){

    Restaurant* curr = head;
    while (curr != nullptr) {
        cout << "Order Id:          " << curr->orderId << endl;
        cout << "Customer Name:     " << curr->custName << endl;
        cout << "Menu Name:         " << curr->menuName << endl;
        cout << "Quantity:          " << curr->quantity << endl;
        cout << "Unit Price:        " << curr->unitPrice << endl;
        cout << "TOTAL:             " << curr->totalPrice << endl;
        cout << "STATUS:            " << curr->status << endl;
        cout << "====================================\n";
        curr = curr->next;
    }
}


int main(){
    Restaurant* head = nullptr;
    Restaurant* tail = nullptr;
    Restaurant* curr = nullptr;
    Queue antrean;
    antrean.front =nullptr;
    antrean.rear = nullptr;
    Stack riwayat;
    riwayat.top = nullptr;
    int pilihMenu = -1;
    while(pilihMenu != 0){
        cout << "\nPilih Menu:    "; cin >> pilihMenu; cin.ignore();
        switch (pilihMenu) {
            case 0:
                cout << "\n[ANDA KELUAR]\n";
                break;
            case 1:{
                    int orderId, quantity, unitPrice;
                    string custName, menuName;
                    cout << "\n[==== TAMBAHKAN PESANAN ====]\n";
                    orderId = uniqueId(head);
                    cout << "Order Id:          " << orderId << endl;
                    cout << "Customer Name:     "; getline(cin, custName);
                    cout << "Menu Name:         "; getline(cin, menuName);
                    cout << "Quantity:          "; cin >> quantity;
                    cout << "Unit Price:        "; cin >> unitPrice;
                    int totalPrice = quantity * unitPrice;
                    cout << "TOTAL:             " << totalPrice << endl;
                    cout << "STATUS:            " << PENDING;
                    if(!(FR01(head, tail, orderId, custName, menuName, quantity, unitPrice, totalPrice))){
                        cout << "\n[GAGAL DI TAMBAHKAN]\n";
                    }else{
                        cout << "\n[SUKSES DI TAMBAHKAN]\n";
                    }   
            }
                break;
            case 2:{
                if(head == nullptr){
                    cout << "\n[KOSONG]\n";
                    break;
                }else{
                    cout << "\n[==== TAMPILKAN SELURUH PESANAN ====]\n";
                    cout << "====================================\n";
                    FR02(head);
                    cout << "[SUKSES MENAMPILKAN]\n";
                }

            }
                break;
            
            case 3:
                break;
            
            default:
                cout << "\n[PILIHAN TIDAK VALID]\n";
                break;
        }
    }

    return 0;
}