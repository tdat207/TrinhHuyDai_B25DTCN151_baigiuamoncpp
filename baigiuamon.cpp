#include <iostream>
#include <vector>
#include <string>

using namespace std;

class Employee {
private:
    int id;
    string name;
    float salary;

public:
    Employee() : id(0), name(""), salary(0) {}
    Employee(int _id, const string& _name, float _salary) : id(_id), name(_name), salary(_salary) {}

    void input(int givenId) {
        id = givenId;

        cout << "Nhap ten nhan vien: ";
        getline(cin >> ws, name);

        cout << "Nhap luong nhan vien: ";
        cin >> salary;
    }

    void printInfo() const {
        cout << "ID: " << id << " - Ten: " << name << " - Luong: " << salary << "\n";
    }

    int getId() const { return id; }
    void setSalary(float s) { salary = s; }
};

class EmployeeManager {
private:
    vector<Employee> list;
    int nextId;

    int findIndexById(int id) const {
        for (int i = 0; i < (int)list.size(); i++) {
            if (list[i].getId() == id) return i;
        }
        return -1;
    }

public:
    EmployeeManager() : nextId(3001) {}

    void addEmployee() {
        Employee e;
        e.input(nextId);
        list.push_back(e);
        nextId++;
        cout << "Da them nhan vien!\n";
    }

    void showAll() const {
        if (list.empty()) {
            cout << "Danh sach rong!\n";
            return;
        }
        for (int i = 0; i < (int)list.size(); i++) {
            list[i].printInfo();
        }
    }

    void updateSalaryById() {
        int id;
        cout << "Nhap ma nhan vien can cap nhat: ";
        cin >> id;

        int pos = findIndexById(id);
        if (pos == -1) {
            cout << "Khong tim thay nhan vien!\n";
            return;
        }

        float s;
        cout << "Nhap luong moi: ";
        cin >> s;
        list[pos].setSalary(s);
        cout << "Cap nhat thanh cong!\n";
    }

    void deleteById() {
        int id;
        cout << "Nhap ma nhan vien can xoa: ";
        cin >> id;

        int pos = findIndexById(id);
        if (pos == -1) {
            cout << "Khong tim thay nhan vien!\n";
            return;
        }

        for (int i = pos; i < (int)list.size() - 1; i++) {
            list[i] = list[i + 1];
        }
        list.pop_back();

        cout << "Da xoa nhan vien!\n";
    }

    void menu() {
        while (true) {
            int choice;
            cout << "\n=========MENU=========\n";
            cout << "1. Them nhan vien\n";
            cout << "2. Hien thi danh sach\n";
            cout << "3. Cap nhat luong\n";
            cout << "4. Xoa nhan vien\n";
            cout << "5. Thoat\n";
            cout << "======================\n";
            cout << "Chon: ";
            cin >> choice;

            switch (choice) {
                case 1:
                    addEmployee();
                    break;
                case 2:
                    showAll();
                    break;
                case 3:
                    updateSalaryById();
                    break;
                case 4:
                    deleteById();
                    break;
                case 5:
                    cout << "Thoat!\n";
                    return;
                default:
                    cout << "Lua chon khong hop le!\n";
            }
        }
    }
};

int main() {
    EmployeeManager manager;
    manager.menu();
    return 0;
}

