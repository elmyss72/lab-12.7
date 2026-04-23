#include <iostream>
#include <fstream>
#include <string>
using namespace std;

struct Node {
    string name;
    int points;
    Node* next;
};

Node* append(Node* head, string name, int points) {
    Node* newNode = new Node{ name, points, nullptr };

    if (!head) return newNode;

    Node* temp = head;
    while (temp->next)
        temp = temp->next;

    temp->next = newNode;
    return head;
}

void printList(Node* head) {
    while (head) {
        cout << head->name << "(" << head->points << ") ";
        head = head->next;
    }
    cout << endl;
}

int countNodes(Node* head) {
    int count = 0;
    while (head) {
        count++;
        head = head->next;
    }
    return count;
}

Node* sortList(Node* head) {
    if (!head) return head;

    bool swapped;
    do {
        swapped = false;
        Node* temp = head;

        while (temp->next) {
            if (temp->points < temp->next->points) {
                swap(temp->name, temp->next->name);
                swap(temp->points, temp->next->points);
                swapped = true;
            }
            temp = temp->next;
        }
    } while (swapped);

    return head;
}

Node* removeHalf(Node* head) {
    int n = countNodes(head);
    int keep = n / 2;

    Node* temp = head;

    cout << "Removed: ";

    for (int i = 0; i < keep; i++) {
        temp = temp->next;
    }

    Node* toDelete = temp;

    while (toDelete) {
        cout << toDelete->name << "(" << toDelete->points << ") ";
        Node* del = toDelete;
        toDelete = toDelete->next;
        delete del;
    }

    cout << endl;

    temp = head;
    for (int i = 1; i < keep; i++)
        temp = temp->next;

    if (temp) temp->next = nullptr;

    return head;
}

Node* loadFromFile(const string& filename) {
    ifstream file(filename);
    Node* head = nullptr;

    string name;
    int points;

    while (file >> name >> points) {
        head = append(head, name, points);
    }

    return head;
}

int runCompetition(Node*& head) {
    int stages = 0;

    while (countNodes(head) > 1) {
        stages++;

        cout << "\nStage " << stages << endl;

        head = sortList(head);

        cout << "Sorted: ";
        printList(head);

        head = removeHalf(head);

        cout << "Remaining: ";
        printList(head);
    }

    return stages;
}

void deleteList(Node* head) {
    while (head) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

#ifndef UNIT_TESTING
int main() {
    Node* head = loadFromFile("teams.txt");

    cout << "Initial teams:\n";
    printList(head);

    int stages = runCompetition(head);

    cout << "\nWinner: ";
    printList(head);

    cout << "Total stages: " << stages << endl;

    deleteList(head);

    return 0;
}
#endif