#include <iostream>
#include <string>

using namespace std;

struct Task {
    string description;
    Task* next;
};

class ToDoList {
private:
    Task* head;

public:
    ToDoList() : head(nullptr) {}

    void addTask(const string& task) {
        Task* newTask = new Task{task, head};
        head = newTask;
        cout << "Task added: " << task << endl;
    }

    void removeTask(int index) {
        if (index < 0) {
            cout << "Invalid task index." << endl;
            return;
        }
        Task* current = head;
        Task* previous = nullptr;
        int count = 0;

        while (current != nullptr && count < index) {
            previous = current;
            current = current->next;
            count++;
        }

        if (current == nullptr) {
            cout << "Invalid task index." << endl;
            return;
        }

        if (previous == nullptr) {
            head = current->next;
        } else {
            previous->next = current->next;
        }

        cout << "Task removed: " << current->description << endl;
        delete current;
    }

    void displayTasks() const {
        if (head == nullptr) {
            cout << "No tasks in the list." << endl;
            return;
        }
        cout << "To-Do List:" << endl;
        Task* current = head;
        int index = 1;
        while (current != nullptr) {
            cout << index++ << ". " << current->description << endl;
            current = current->next;
        }
    }

    ~ToDoList() {
        while (head != nullptr) {
            Task* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

int main() {
    ToDoList todo;
    int choice;
    string task;
    int index;

    do {
        cout << "\nTo-Do List Manager" << endl;
        cout << "1. Add Task" << endl;
        cout << "2. Remove Task" << endl;
        cout << "3. Display Tasks" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter the task: ";
                cin.ignore();
                getline(cin, task);
                todo.addTask(task);
                break;
            case 2:
                cout << "Enter the task number to remove: ";
                cin >> index;
                todo.removeTask(index - 1);
                break;
            case 3:
                todo.displayTasks();
                break;
            case 4:
                cout << "Exiting..." << endl;
                break;
            default:
                cout << "Invalid choice. Please try again." << endl;
        }
    } while (choice != 4);

    return 0;
}

