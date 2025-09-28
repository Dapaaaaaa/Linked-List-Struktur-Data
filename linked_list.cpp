#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

// ==================== SINGLE LINKED LIST ====================

struct SLNode {
    int data;
    SLNode* next;
    
    SLNode(int value) : data(value), next(nullptr) {}
};

class SingleLinkedList {
private:
    SLNode* head;
    int size;

public:
    SingleLinkedList() : head(nullptr), size(0) {}
    
    ~SingleLinkedList() {
        clear();
    }
    
    void insertAtBeginning(int value) {
        SLNode* newNode = new SLNode(value);
        newNode->next = head;
        head = newNode;
        size++;
        cout << "✓ Berhasil menambahkan " << value << " di awal list" << endl;
    }
    
    void insertAtEnd(int value) {
        SLNode* newNode = new SLNode(value);
        
        if (head == nullptr) {
            head = newNode;
        } else {
            SLNode* current = head;
            while (current->next != nullptr) {
                current = current->next;
            }
            current->next = newNode;
        }
        size++;
        cout << "✓ Berhasil menambahkan " << value << " di akhir list" << endl;
    }
    
    void insertAtPosition(int value, int position) {
        if (position < 0 || position > size) {
            cout << "✗ Posisi tidak valid! (0-" << size << ")" << endl;
            return;
        }
        
        if (position == 0) {
            insertAtBeginning(value);
            return;
        }
        
        SLNode* newNode = new SLNode(value);
        SLNode* current = head;
        
        for (int i = 0; i < position - 1; i++) {
            current = current->next;
        }
        
        newNode->next = current->next;
        current->next = newNode;
        size++;
        cout << "✓ Berhasil menambahkan " << value << " di posisi " << position << endl;
    }
    
    void deleteFromBeginning() {
        if (head == nullptr) {
            cout << "✗ List kosong! Tidak ada yang bisa dihapus." << endl;
            return;
        }
        
        SLNode* temp = head;
        head = head->next;
        cout << "✓ Berhasil menghapus " << temp->data << " dari awal list" << endl;
        delete temp;
        size--;
    }
    
    void deleteFromEnd() {
        if (head == nullptr) {
            cout << "✗ List kosong! Tidak ada yang bisa dihapus." << endl;
            return;
        }
        
        if (head->next == nullptr) {
            cout << "✓ Berhasil menghapus " << head->data << " dari akhir list" << endl;
            delete head;
            head = nullptr;
            size--;
            return;
        }
        
        SLNode* current = head;
        while (current->next->next != nullptr) {
            current = current->next;
        }
        
        cout << "✓ Berhasil menghapus " << current->next->data << " dari akhir list" << endl;
        delete current->next;
        current->next = nullptr;
        size--;
    }
    
    void deleteByValue(int value) {
        if (head == nullptr) {
            cout << "✗ List kosong! Tidak ada yang bisa dihapus." << endl;
            return;
        }
        
        if (head->data == value) {
            deleteFromBeginning();
            return;
        }
        
        SLNode* current = head;
        while (current->next != nullptr && current->next->data != value) {
            current = current->next;
        }
        
        if (current->next == nullptr) {
            cout << "✗ Nilai " << value << " tidak ditemukan dalam list!" << endl;
            return;
        }
        
        SLNode* temp = current->next;
        current->next = temp->next;
        cout << "✓ Berhasil menghapus nilai " << value << " dari list" << endl;
        delete temp;
        size--;
    }
    
    int search(int value) {
        SLNode* current = head;
        int position = 0;
        
        while (current != nullptr) {
            if (current->data == value) {
                return position;
            }
            current = current->next;
            position++;
        }
        return -1;
    }
    
    void update(int position, int newValue) {
        if (position < 0 || position >= size) {
            cout << "✗ Posisi tidak valid! (0-" << size-1 << ")" << endl;
            return;
        }
        
        SLNode* current = head;
        for (int i = 0; i < position; i++) {
            current = current->next;
        }
        
        int oldValue = current->data;
        current->data = newValue;
        cout << "✓ Berhasil mengubah nilai di posisi " << position 
            << " dari " << oldValue << " menjadi " << newValue << endl;
    }
    
    void display() {
        if (head == nullptr) {
            cout << "📋 List kosong!" << endl;
            return;
        }
        
        cout << "📋 Single Linked List: ";
        SLNode* current = head;
        while (current != nullptr) {
            cout << "[" << current->data << "]";
            if (current->next != nullptr) {
                cout << " -> ";
            }
            current = current->next;
        }
        cout << " -> NULL" << endl;
    }
    
    // void reverse() {
    //     if (head == nullptr || head->next == nullptr) {
    //         return;
    //     }
        
    //     SLNode* prev = nullptr;
    //     SLNode* current = head;
    //     SLNode* next = nullptr;
        
    //     while (current != nullptr) {
    //         next = current->next;
    //         current->next = prev;
    //         prev = current;
    //         current = next;
    //     }
        
    //     head = prev;
    //     cout << "✓ List berhasil dibalik!" << endl;
    // }
    
    int getSize() { return size; }
    bool isEmpty() { return head == nullptr; }
    
    void clear() {
        while (head != nullptr) {
            SLNode* temp = head;
            head = head->next;
            delete temp;
        }
        size = 0;
        cout << "✓ Single Linked List berhasil dikosongkan!" << endl;
    }
};

// ==================== DOUBLE LINKED LIST ====================

struct DLNode {
    int data;
    DLNode* next;
    DLNode* prev;
    
    DLNode(int value) : data(value), next(nullptr), prev(nullptr) {}
};

class DoubleLinkedList {
private:
    DLNode* head;
    DLNode* tail;
    int size;

public:
    DoubleLinkedList() : head(nullptr), tail(nullptr), size(0) {}
    
    ~DoubleLinkedList() {
        clear();
    }
    
    void insertAtBeginning(int value) {
        DLNode* newNode = new DLNode(value);
        
        if (head == nullptr) {
            head = tail = newNode;
        } else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        size++;
        cout << "✓ Berhasil menambahkan " << value << " di awal list" << endl;
    }
    
    void insertAtEnd(int value) {
        DLNode* newNode = new DLNode(value);
        
        if (tail == nullptr) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        size++;
        cout << "✓ Berhasil menambahkan " << value << " di akhir list" << endl;
    }
    
    void insertAtPosition(int value, int position) {
        if (position < 0 || position > size) {
            cout << "✗ Posisi tidak valid! (0-" << size << ")" << endl;
            return;
        }
        
        if (position == 0) {
            insertAtBeginning(value);
            return;
        }
        
        if (position == size) {
            insertAtEnd(value);
            return;
        }
        
        DLNode* newNode = new DLNode(value);
        DLNode* current = head;
        
        for (int i = 0; i < position; i++) {
            current = current->next;
        }
        
        newNode->next = current;
        newNode->prev = current->prev;
        current->prev->next = newNode;
        current->prev = newNode;
        size++;
        cout << "✓ Berhasil menambahkan " << value << " di posisi " << position << endl;
    }
    
    void deleteFromBeginning() {
        if (head == nullptr) {
            cout << "✗ List kosong! Tidak ada yang bisa dihapus." << endl;
            return;
        }
        
        DLNode* temp = head;
        cout << "✓ Berhasil menghapus " << temp->data << " dari awal list" << endl;
        
        if (head == tail) {
            head = tail = nullptr;
        } else {
            head = head->next;
            head->prev = nullptr;
        }
        
        delete temp;
        size--;
    }
    
    void deleteFromEnd() {
        if (tail == nullptr) {
            cout << "✗ List kosong! Tidak ada yang bisa dihapus." << endl;
            return;
        }
        
        DLNode* temp = tail;
        cout << "✓ Berhasil menghapus " << temp->data << " dari akhir list" << endl;
        
        if (head == tail) {
            head = tail = nullptr;
        } else {
            tail = tail->prev;
            tail->next = nullptr;
        }
        
        delete temp;
        size--;
    }
    
    void deleteByValue(int value) {
        if (head == nullptr) {
            cout << "✗ List kosong! Tidak ada yang bisa dihapus." << endl;
            return;
        }
        
        DLNode* current = head;
        while (current != nullptr && current->data != value) {
            current = current->next;
        }
        
        if (current == nullptr) {
            cout << "✗ Nilai " << value << " tidak ditemukan dalam list!" << endl;
            return;
        }
        
        if (current == head && current == tail) {
            head = tail = nullptr;
        } else if (current == head) {
            head = head->next;
            head->prev = nullptr;
        } else if (current == tail) {
            tail = tail->prev;
            tail->next = nullptr;
        } else {
            current->prev->next = current->next;
            current->next->prev = current->prev;
        }
        
        cout << "✓ Berhasil menghapus nilai " << value << " dari list" << endl;
        delete current;
        size--;
    }
    
    int search(int value) {
        DLNode* current = head;
        int position = 0;
        
        while (current != nullptr) {
            if (current->data == value) {
                return position;
            }
            current = current->next;
            position++;
        }
        return -1;
    }
    
    void displayForward() {
        if (head == nullptr) {
            cout << "📋 List kosong!" << endl;
            return;
        }
        
        cout << "📋 Double Linked List (Forward): NULL <- ";
        DLNode* current = head;
        while (current != nullptr) {
            cout << "[" << current->data << "]";
            if (current->next != nullptr) {
                cout << " <-> ";
            }
            current = current->next;
        }
        cout << " -> NULL" << endl;
    }
    
    void displayBackward() {
        if (tail == nullptr) {
            cout << "📋 List kosong!" << endl;
            return;
        }
        
        cout << "📋 Double Linked List (Backward): NULL <- ";
        DLNode* current = tail;
        while (current != nullptr) {
            cout << "[" << current->data << "]";
            if (current->prev != nullptr) {
                cout << " <-> ";
            }
            current = current->prev;
        }
        cout << " -> NULL" << endl;
    }
    
    int getSize() { return size; }
    bool isEmpty() { return head == nullptr; }
    
    void clear() {
        while (head != nullptr) {
            DLNode* temp = head;
            head = head->next;
            delete temp;
        }
        head = tail = nullptr;
        size = 0;
        cout << "✓ Double Linked List berhasil dikosongkan!" << endl;
    }
};

// ==================== CIRCULAR LINKED LIST ====================

struct CLNode {
    int data;
    CLNode* next;
    
    CLNode(int value) : data(value), next(nullptr) {}
};

class CircularLinkedList {
private:
    CLNode* tail;  // Menggunakan tail pointer untuk efisiensi
    int size;

public:
    CircularLinkedList() : tail(nullptr), size(0) {}
    
    ~CircularLinkedList() {
        clear();
    }
    
    void insertAtBeginning(int value) {
        CLNode* newNode = new CLNode(value);
        
        if (tail == nullptr) {
            tail = newNode;
            newNode->next = newNode;
        } else {
            newNode->next = tail->next;
            tail->next = newNode;
        }
        size++;
        cout << "✓ Berhasil menambahkan " << value << " di awal list" << endl;
    }
    
    void insertAtEnd(int value) {
        CLNode* newNode = new CLNode(value);
        
        if (tail == nullptr) {
            tail = newNode;
            newNode->next = newNode;
        } else {
            newNode->next = tail->next;
            tail->next = newNode;
            tail = newNode;
        }
        size++;
        cout << "✓ Berhasil menambahkan " << value << " di akhir list" << endl;
    }
    
    void deleteFromBeginning() {
        if (tail == nullptr) {
            cout << "✗ List kosong! Tidak ada yang bisa dihapus." << endl;
            return;
        }
        
        CLNode* head = tail->next;
        cout << "✓ Berhasil menghapus " << head->data << " dari awal list" << endl;
        
        if (tail == head) {  // Hanya satu elemen
            delete tail;
            tail = nullptr;
        } else {
            tail->next = head->next;
            delete head;
        }
        size--;
    }
    
    void deleteFromEnd() {
        if (tail == nullptr) {
            cout << "✗ List kosong! Tidak ada yang bisa dihapus." << endl;
            return;
        }
        
        cout << "✓ Berhasil menghapus " << tail->data << " dari akhir list" << endl;
        
        if (tail->next == tail) {  // Hanya satu elemen
            delete tail;
            tail = nullptr;
        } else {
            CLNode* current = tail->next;
            while (current->next != tail) {
                current = current->next;
            }
            current->next = tail->next;
            delete tail;
            tail = current;
        }
        size--;
    }
    
    void deleteByValue(int value) {
        if (tail == nullptr) {
            cout << "✗ List kosong! Tidak ada yang bisa dihapus." << endl;
            return;
        }
        
        CLNode* head = tail->next;
        
        // Jika hanya satu elemen dan itu adalah yang dicari
        if (tail == head && head->data == value) {
            delete tail;
            tail = nullptr;
            size--;
            cout << "✓ Berhasil menghapus nilai " << value << " dari list" << endl;
            return;
        }
        
        // Jika elemen pertama yang dicari
        if (head->data == value) {
            deleteFromBeginning();
            return;
        }
        
        // Cari elemen di tengah atau akhir
        CLNode* current = head;
        while (current->next != head && current->next->data != value) {
            current = current->next;
        }
        
        if (current->next == head) {
            cout << "✗ Nilai " << value << " tidak ditemukan dalam list!" << endl;
            return;
        }
        
        CLNode* nodeToDelete = current->next;
        if (nodeToDelete == tail) {
            tail = current;
        }
        current->next = nodeToDelete->next;
        cout << "✓ Berhasil menghapus nilai " << value << " dari list" << endl;
        delete nodeToDelete;
        size--;
    }
    
    int search(int value) {
        if (tail == nullptr) return -1;
        
        CLNode* current = tail->next;  // head
        int position = 0;
        
        do {
            if (current->data == value) {
                return position;
            }
            current = current->next;
            position++;
        } while (current != tail->next);
        
        return -1;
    }
    
    void display() {
        if (tail == nullptr) {
            cout << "📋 List kosong!" << endl;
            return;
        }
        
        cout << "📋 Circular Linked List: ";
        CLNode* current = tail->next;  // head
        do {
            cout << "[" << current->data << "]";
            current = current->next;
            if (current != tail->next) {
                cout << " -> ";
            }
        } while (current != tail->next);
        cout << " -> [kembali ke awal...]" << endl;
    }
    
    int getSize() { return size; }
    bool isEmpty() { return tail == nullptr; }
    
    void clear() {
        if (tail == nullptr) return;
        
        CLNode* current = tail->next;
        while (current != tail) {
            CLNode* temp = current;
            current = current->next;
            delete temp;
        }
        delete tail;
        tail = nullptr;
        size = 0;
        cout << "✓ Circular Linked List berhasil dikosongkan!" << endl;
    }
};

// ==================== DOUBLE CIRCULAR LINKED LIST ====================

struct DCLNode {
    int data;
    DCLNode* next;
    DCLNode* prev;
    
    DCLNode(int value) : data(value), next(nullptr), prev(nullptr) {}
};

class DoubleCircularLinkedList {
private:
    DCLNode* tail;
    int size;

public:
    DoubleCircularLinkedList() : tail(nullptr), size(0) {}
    
    ~DoubleCircularLinkedList() {
        clear();
    }
    
    void insertAtBeginning(int value) {
        DCLNode* newNode = new DCLNode(value);
        
        if (tail == nullptr) {
            tail = newNode;
            newNode->next = newNode;
            newNode->prev = newNode;
        } else {
            newNode->next = tail->next;
            newNode->prev = tail;
            tail->next->prev = newNode;
            tail->next = newNode;
        }
        size++;
        cout << "✓ Berhasil menambahkan " << value << " di awal list" << endl;
    }
    
    void insertAtEnd(int value) {
        DCLNode* newNode = new DCLNode(value);
        
        if (tail == nullptr) {
            tail = newNode;
            newNode->next = newNode;
            newNode->prev = newNode;
        } else {
            newNode->next = tail->next;
            newNode->prev = tail;
            tail->next->prev = newNode;
            tail->next = newNode;
            tail = newNode;
        }
        size++;
        cout << "✓ Berhasil menambahkan " << value << " di akhir list" << endl;
    }
    
    void deleteFromBeginning() {
        if (tail == nullptr) {
            cout << "✗ List kosong! Tidak ada yang bisa dihapus." << endl;
            return;
        }
        
        DCLNode* head = tail->next;
        cout << "✓ Berhasil menghapus " << head->data << " dari awal list" << endl;
        
        if (tail == head) {
            delete tail;
            tail = nullptr;
        } else {
            tail->next = head->next;
            head->next->prev = tail;
            delete head;
        }
        size--;
    }
    
    void deleteFromEnd() {
        if (tail == nullptr) {
            cout << "✗ List kosong! Tidak ada yang bisa dihapus." << endl;
            return;
        }
        
        cout << "✓ Berhasil menghapus " << tail->data << " dari akhir list" << endl;
        
        if (tail->next == tail) {
            delete tail;
            tail = nullptr;
        } else {
            DCLNode* newTail = tail->prev;
            newTail->next = tail->next;
            tail->next->prev = newTail;
            delete tail;
            tail = newTail;
        }
        size--;
    }
    
    void deleteByValue(int value) {
        if (tail == nullptr) {
            cout << "✗ List kosong! Tidak ada yang bisa dihapus." << endl;
            return;
        }
        
        DCLNode* current = tail->next;
        do {
            if (current->data == value) {
                if (current == tail && current->next == current) {
                    delete tail;
                    tail = nullptr;
                } else if (current == tail->next) {
                    deleteFromBeginning();
                    return;
                } else if (current == tail) {
                    deleteFromEnd();
                    return;
                } else {
                    current->prev->next = current->next;
                    current->next->prev = current->prev;
                    delete current;
                }
                cout << "✓ Berhasil menghapus nilai " << value << " dari list" << endl;
                size--;
                return;
            }
            current = current->next;
        } while (current != tail->next);
        
        cout << "✗ Nilai " << value << " tidak ditemukan dalam list!" << endl;
    }
    
    int search(int value) {
        if (tail == nullptr) return -1;
        
        DCLNode* current = tail->next;
        int position = 0;
        
        do {
            if (current->data == value) {
                return position;
            }
            current = current->next;
            position++;
        } while (current != tail->next);
        
        return -1;
    }
    
    void display() {
        if (tail == nullptr) {
            cout << "📋 List kosong!" << endl;
            return;
        }
        
        cout << "📋 Double Circular Linked List: ";
        DCLNode* current = tail->next;
        do {
            cout << "[" << current->data << "]";
            current = current->next;
            if (current != tail->next) {
                cout << " <-> ";
            }
        } while (current != tail->next);
        cout << " -> [kembali ke awal...]" << endl;
    }
    
    int getSize() { return size; }
    bool isEmpty() { return tail == nullptr; }
    
    void clear() {
        if (tail == nullptr) return;
        
        DCLNode* current = tail->next;
        while (current != tail) {
            DCLNode* temp = current;
            current = current->next;
            delete temp;
        }
        delete tail;
        tail = nullptr;
        size = 0;
        cout << "✓ Double Circular Linked List berhasil dikosongkan!" << endl;
    }
};

void displayMainMenu() {
    cout << "\n" << string(60, '=') << endl;
    cout << "           PROGRAM LINKED LIST - KELOMPOK 6" << endl;
    cout << string(60, '=') << endl;
    cout << "1. Single Linked List" << endl;
    cout << "2. Double Linked List" << endl;
    cout << "3. Circular Linked List" << endl;
    cout << "4. Double Circular Linked List" << endl;
    cout << "0. Keluar" << endl;
    cout << string(60, '-') << endl;
    cout << "Pilihan: ";
}

void displaySingleMenu() {
    cout << "\n" << string(50, '=') << endl;
    cout << "        SINGLE LINKED LIST OPERATIONS" << endl;
    cout << string(50, '=') << endl;
    cout << "1.  Insert di awal" << endl;
    cout << "2.  Insert di akhir" << endl;
    cout << "3.  Insert di posisi tertentu" << endl;
    cout << "4.  Delete dari awal" << endl;
    cout << "5.  Delete dari akhir" << endl;
    cout << "6.  Delete berdasarkan nilai" << endl;
    cout << "7.  Cari elemen" << endl;
    cout << "8.  Update elemen" << endl;
    cout << "9.  Tampilkan list" << endl;
    cout << "10. Ukuran list" << endl;
    cout << "11. Kosongkan list" << endl;
    cout << "0.  Kembali ke menu utama" << endl;
    cout << string(50, '-') << endl;
    cout << "Pilihan: ";
}

void displayDoubleMenu() {
    cout << "\n" << string(50, '=') << endl;
    cout << "        DOUBLE LINKED LIST OPERATIONS" << endl;
    cout << string(50, '=') << endl;
    cout << "1.  Insert di awal" << endl;
    cout << "2.  Insert di akhir" << endl;
    cout << "3.  Insert di posisi tertentu" << endl;
    cout << "4.  Delete dari awal" << endl;
    cout << "5.  Delete dari akhir" << endl;
    cout << "6.  Delete berdasarkan nilai" << endl;
    cout << "7.  Cari elemen" << endl;
    cout << "8.  Tampilkan forward" << endl;
    cout << "9.  Tampilkan backward" << endl;
    cout << "10. Ukuran list" << endl;
    cout << "11. Kosongkan list" << endl;
    cout << "0.  Kembali ke menu utama" << endl;
    cout << string(50, '-') << endl;
    cout << "Pilihan: ";
}

void displayCircularMenu() {
    cout << "\n" << string(50, '=') << endl;
    cout << "        CIRCULAR LINKED LIST OPERATIONS" << endl;
    cout << string(50, '=') << endl;
    cout << "1.  Insert di awal" << endl;
    cout << "2.  Insert di akhir" << endl;
    cout << "3.  Delete dari awal" << endl;
    cout << "4.  Delete dari akhir" << endl;
    cout << "5.  Delete berdasarkan nilai" << endl;
    cout << "6.  Cari elemen" << endl;
    cout << "7.  Tampilkan list" << endl;
    cout << "8.  Ukuran list" << endl;
    cout << "9.  Kosongkan list" << endl;
    cout << "0.  Kembali ke menu utama" << endl;
    cout << string(50, '-') << endl;
    cout << "Pilihan: ";
}

void displayDoubleCircularMenu() {
    cout << "\n" << string(50, '=') << endl;
    cout << "      DOUBLE CIRCULAR LINKED LIST OPERATIONS" << endl;
    cout << string(50, '=') << endl;
    cout << "1.  Insert di awal" << endl;
    cout << "2.  Insert di akhir" << endl;
    cout << "3.  Delete dari awal" << endl;
    cout << "4.  Delete dari akhir" << endl;
    cout << "5.  Delete berdasarkan nilai" << endl;
    cout << "6.  Cari elemen" << endl;
    cout << "7.  Tampilkan list" << endl;
    cout << "8.  Ukuran list" << endl;
    cout << "9.  Kosongkan list" << endl;
    cout << "0.  Kembali ke menu utama" << endl;
    cout << string(50, '-') << endl;
    cout << "Pilihan: ";
}

void showComparison() {
    cout << "\n" << string(80, '=') << endl;
    cout << "                    PERBANDINGAN JENIS LINKED LIST" << endl;
    cout << string(80, '=') << endl;

    cout << left << setw(25) << "Aspek" << setw(12) << "Single"
         << setw(12) << "Double" << setw(12) << "Circular" << setw(17) << "Double Circular" << endl;
    cout << string(80, '-') << endl;

    cout << left << setw(25) << "Memory per Node" << setw(12) << "Data + 1 Pointer"
         << setw(12) << "Data + 2 Pointer" << setw(12) << "Data + 1 Pointer" << setw(17) << "Data + 2 Pointer" << endl;

    cout << left << setw(25) << "Insert at Beginning" << setw(12) << "O(1)"
         << setw(12) << "O(1)" << setw(12) << "O(1)" << setw(17) << "O(1)" << endl;

    cout << left << setw(25) << "Insert at End" << setw(12) << "O(n)"
         << setw(12) << "O(1)" << setw(12) << "O(1)" << setw(17) << "O(1)" << endl;

    cout << left << setw(25) << "Delete from Beginning" << setw(12) << "O(1)"
         << setw(12) << "O(1)" << setw(12) << "O(1)" << setw(17) << "O(1)" << endl;

    cout << left << setw(25) << "Delete from End" << setw(12) << "O(n)"
         << setw(12) << "O(1)" << setw(12) << "O(n)" << setw(17) << "O(1)" << endl;

    cout << left << setw(25) << "Backward Traversal" << setw(12) << "Tidak bisa"
         << setw(12) << "Bisa" << setw(12) << "Tidak bisa" << setw(17) << "Bisa" << endl;

    cout << left << setw(25) << "Circular Navigation" << setw(12) << "Tidak"
         << setw(12) << "Tidak" << setw(12) << "Ya" << setw(17) << "Ya" << endl;

    cout << left << setw(25) << "Space Efficiency" << setw(12) << "Paling efisien"
         << setw(12) << "Kurang efisien" << setw(12) << "Efisien" << setw(17) << "Kurang efisien" << endl;

    cout << left << setw(25) << "Use Cases" << setw(12) << "General purpose"
         << setw(12) << "Browser history" << setw(12) << "Round robin" << setw(17) << "Advanced navigation" << endl;

    cout << string(80, '=') << endl;
}

void showComplexity() {
    cout << "\n" << string(80, '=') << endl;
    cout << "                   KOMPLEKSITAS WAKTU OPERASI" << endl;
    cout << string(80, '=') << endl;

    cout << left << setw(25) << "Operasi" << setw(12) << "Single LL"
         << setw(12) << "Double LL" << setw(12) << "Circular LL" << setw(17) << "Double Circular LL" << endl;
    cout << string(80, '-') << endl;

    cout << left << setw(25) << "Search" << setw(12) << "O(n)"
         << setw(12) << "O(n)" << setw(12) << "O(n)" << setw(17) << "O(n)" << endl;

    cout << left << setw(25) << "Insert Beginning" << setw(12) << "O(1)"
         << setw(12) << "O(1)" << setw(12) << "O(1)" << setw(17) << "O(1)" << endl;

    cout << left << setw(25) << "Insert End" << setw(12) << "O(n)"
         << setw(12) << "O(1)" << setw(12) << "O(1)" << setw(17) << "O(1)" << endl;

    cout << left << setw(25) << "Insert Middle" << setw(12) << "O(n)"
         << setw(12) << "O(n)" << setw(12) << "O(n)" << setw(17) << "O(n)" << endl;

    cout << left << setw(25) << "Delete Beginning" << setw(12) << "O(1)"
         << setw(12) << "O(1)" << setw(12) << "O(1)" << setw(17) << "O(1)" << endl;

    cout << left << setw(25) << "Delete End" << setw(12) << "O(n)"
         << setw(12) << "O(1)" << setw(12) << "O(n)" << setw(17) << "O(1)" << endl;

    cout << left << setw(25) << "Delete Middle" << setw(12) << "O(n)"
         << setw(12) << "O(n)" << setw(12) << "O(n)" << setw(17) << "O(n)" << endl;

    cout << left << setw(25) << "Traversal" << setw(12) << "O(n)"
         << setw(12) << "O(n)" << setw(12) << "O(n)" << setw(17) << "O(n)" << endl;

    cout << "\n Catatan:" << endl;
    cout << "• n = jumlah elemen dalam list" << endl;
    cout << "• Double LL memiliki tail pointer sehingga insert/delete end O(1)" << endl;
    cout << "• Circular LL menggunakan tail pointer untuk efisiensi insert end" << endl;
    cout << "• Double Circular LL menggabungkan keunggulan double dan circular LL" << endl;
    cout << string(80, '=') << endl;
}

void singleLinkedListMenu() {
    SingleLinkedList sll;
    int choice, value, position;
    
    // Data contoh
    cout << "\n Inisialisasi Single Linked List dengan data contoh..." << endl;
    sll.insertAtEnd(10);
    sll.insertAtEnd(20);
    sll.insertAtEnd(30);
    sll.display();
    
while (true) {
        displaySingleMenu();
        cin >> choice;
        
        switch (choice) {
            case 1:
                cout << "Masukkan nilai: ";
                cin >> value;
                sll.insertAtBeginning(value);
                sll.display();
                break;
            case 2:
                cout << "Masukkan nilai: ";
                cin >> value;
                sll.insertAtEnd(value);
                sll.display();
                break;
            case 3:
                cout << "Masukkan nilai: ";
                cin >> value;
                cout << "Masukkan posisi (0-" << sll.getSize() << "): ";
                cin >> position;
                sll.insertAtPosition(value, position);
                sll.display();
                break;
            case 4:
                sll.deleteFromBeginning();
                sll.display();
                break;
            case 5:
                sll.deleteFromEnd();
                sll.display();
                break;
            case 6:
                cout << "Masukkan nilai yang akan dihapus: ";
                cin >> value;
                sll.deleteByValue(value);
                sll.display();
                break;
            case 7:
                cout << "Masukkan nilai yang dicari: ";
                cin >> value;
                position = sll.search(value);
                if (position != -1) {
                    cout << "✓ Nilai " << value << " ditemukan di posisi " << position << endl;
                } else {
                    cout << "✗ Nilai " << value << " tidak ditemukan!" << endl;
                }
                break;
            case 8:
                cout << "Masukkan posisi (0-" << sll.getSize()-1 << "): ";
                cin >> position;
                cout << "Masukkan nilai baru: ";
                cin >> value;
                sll.update(position, value);
                sll.display();
                break;
            case 9:
                sll.display();
                break;
            case 10:
                cout << " Ukuran list: " << sll.getSize() << " elemen" << endl;
                break;
            case 11:
                sll.clear();
                break;
            case 0:
                return;
            default:
                cout << "✗ Pilihan tidak valid!" << endl;
        }
        
        cout << "\n  Tekan Enter untuk melanjutkan...";
        cin.ignore();
        cin.get();
    }
}

void doubleLinkedListMenu() {
    DoubleLinkedList dll;
    int choice, value, position;
    
    // Data contoh
    cout << "\n Inisialisasi Double Linked List dengan data contoh..." << endl;
    dll.insertAtEnd(15);
    dll.insertAtEnd(25);
    dll.insertAtEnd(35);
    dll.displayForward();
    
    while (true) {
        displayDoubleMenu();
        cin >> choice;
        
        switch (choice) {
            case 1:
                cout << "Masukkan nilai: ";
                cin >> value;
                dll.insertAtBeginning(value);
                dll.displayForward();
                break;
            case 2:
                cout << "Masukkan nilai: ";
                cin >> value;
                dll.insertAtEnd(value);
                dll.displayForward();
                break;
            case 3:
                cout << "Masukkan nilai: ";
                cin >> value;
                cout << "Masukkan posisi (0-" << dll.getSize() << "): ";
                cin >> position;
                dll.insertAtPosition(value, position);
                dll.displayForward();
                break;
            case 4:
                dll.deleteFromBeginning();
                dll.displayForward();
                break;
            case 5:
                dll.deleteFromEnd();
                dll.displayForward();
                break;
            case 6:
                cout << "Masukkan nilai yang akan dihapus: ";
                cin >> value;
                dll.deleteByValue(value);
                dll.displayForward();
                break;
            case 7:
                cout << "Masukkan nilai yang dicari: ";
                cin >> value;
                position = dll.search(value);
                if (position != -1) {
                    cout << "✓ Nilai " << value << " ditemukan di posisi " << position << endl;
                } else {
                    cout << "✗ Nilai " << value << " tidak ditemukan!" << endl;
                }
                break;
            case 8:
                dll.displayForward();
                break;
            case 9:
                dll.displayBackward();
                break;
            case 10:
                cout << " Ukuran list: " << dll.getSize() << " elemen" << endl;
                break;
            case 11:
                dll.clear();
                break;
            case 0:
                return;
            default:
                cout << "✗ Pilihan tidak valid!" << endl;
        }
        
        cout << "\n⏸  Tekan Enter untuk melanjutkan...";
        cin.ignore();
        cin.get();
    }
}

void circularLinkedListMenu() {
    CircularLinkedList cll;
    int choice, value, position;
    
    // Data contoh
    cout << "\n Inisialisasi Circular Linked List dengan data contoh..." << endl;
    cll.insertAtEnd(100);
    cll.insertAtEnd(200);
    cll.insertAtEnd(300);
    cll.display();
    
    while (true) {
        displayCircularMenu();
        cin >> choice;
        
        switch (choice) {
            case 1:
                cout << "Masukkan nilai: ";
                cin >> value;
                cll.insertAtBeginning(value);
                cll.display();
                break;
            case 2:
                cout << "Masukkan nilai: ";
                cin >> value;
                cll.insertAtEnd(value);
                cll.display();
                break;
            case 3:
                cll.deleteFromBeginning();
                cll.display();
                break;
            case 4:
                cll.deleteFromEnd();
                cll.display();
                break;
            case 5:
                cout << "Masukkan nilai yang akan dihapus: ";
                cin >> value;
                cll.deleteByValue(value);
                cll.display();
                break;
            case 6:
                cout << "Masukkan nilai yang dicari: ";
                cin >> value;
                position = cll.search(value);
                if (position != -1) {
                    cout << "✓ Nilai " << value << " ditemukan di posisi " << position << endl;
                } else {
                    cout << "✗ Nilai " << value << " tidak ditemukan!" << endl;
                }
                break;
            case 7:
                cll.display();
                break;
            case 8:
                cout << " Ukuran list: " << cll.getSize() << " elemen" << endl;
                break;
            case 9:
                cll.clear();
                break;
            case 0:
                return;
            default:
                cout << "✗ Pilihan tidak valid!" << endl;
        }
        
        cout << "\n  Tekan Enter untuk melanjutkan...";
        cin.ignore();
        cin.get();
    }
}

void doubleCircularLinkedListMenu() {
    DoubleCircularLinkedList dcll;
    int choice, value, position;

    // Data contoh
    cout << "\n Inisialisasi Double Circular Linked List dengan data contoh..." << endl;
    dcll.insertAtEnd(400);
    dcll.insertAtEnd(500);
    dcll.insertAtEnd(600);
    dcll.display();

    while (true) {
        displayDoubleCircularMenu();
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Masukkan nilai: ";
                cin >> value;
                dcll.insertAtBeginning(value);
                dcll.display();
                break;
            case 2:
                cout << "Masukkan nilai: ";
                cin >> value;
                dcll.insertAtEnd(value);
                dcll.display();
                break;
            case 3:
                dcll.deleteFromBeginning();
                dcll.display();
                break;
            case 4:
                dcll.deleteFromEnd();
                dcll.display();
                break;
            case 5:
                cout << "Masukkan nilai yang akan dihapus: ";
                cin >> value;
                dcll.deleteByValue(value);
                dcll.display();
                break;
            case 6:
                cout << "Masukkan nilai yang dicari: ";
                cin >> value;
                position = dcll.search(value);
                if (position != -1) {
                    cout << "✓ Nilai " << value << " ditemukan di posisi " << position << endl;
                } else {
                    cout << "✗ Nilai " << value << " tidak ditemukan!" << endl;
                }
                break;
            case 7:
                dcll.display();
                break;
            case 8:
                cout << " Ukuran list: " << dcll.getSize() << " elemen" << endl;
                break;
            case 9:
                dcll.clear();
                break;
            case 0:
                return;
            default:
                cout << "✗ Pilihan tidak valid!" << endl;
        }

        cout << "\n  Tekan Enter untuk melanjutkan...";
        cin.ignore();
        cin.get();
    }
}

int main() {
    int choice;
    
    cout << "\n Selamat datang di Program Linked List Kelompok 6! " << endl;
    cout << "Program ini menyediakan implementasi lengkap dari:" << endl;
    cout << "• Single Linked List" << endl;
    cout << "• Double Linked List" << endl;
    cout << "• Circular Linked List" << endl;
    cout << "• Double Circular Linked List" << endl;
    
    while (true) {
        displayMainMenu();
        cin >> choice;
        
        switch (choice) {
            case 1:
                singleLinkedListMenu();
                break;
            case 2:
                doubleLinkedListMenu();
                break;
            case 3:
                circularLinkedListMenu();
                break;
            case 4:
                doubleCircularLinkedListMenu();
                break;
            case 0:
                cout << "\n Terima kasih telah menggunakan program ini!" << endl;
                cout << "Program dikembangkan oleh Kelompok 6" << endl;
                cout << "Mata Kuliah: Struktur Data" << endl;
                return 0;
            default:
                cout << "✗ Pilihan tidak valid!" << endl;
        }
        
        cout << "\n Tekan Enter untuk kembali ke menu utama...";
        cin.ignore();
        cin.get();
    }
    
    return 0;
}