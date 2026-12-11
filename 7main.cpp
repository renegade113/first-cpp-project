#include <iostream>
#include <sstream>
#include <string>
#include <utility>

struct Node {
    int value;
    Node* next;
};

bool startsWithThree(int value) {
    while (value >= 10) {
        value /= 10;
    }
    return value == 3;
}

bool isPrime(int value) {
    if (value < 2) {
        return false;
    }
    for (int divisor = 2; divisor <= value / divisor; ++divisor) {
        if (value % divisor == 0) {
            return false;
        }
    }
    return true;
}

void sortByLastDigit(Node* head) {
    bool swapped;
    do {
        swapped = false;
        for (Node* node = head; node && node->next; node = node->next) {
            if (node->value % 10 < node->next->value % 10) {
                std::swap(node->value, node->next->value);
                swapped = true;
            }
        }
    } while (swapped);
}

void removeEvensAndDuplicatePrimes(Node*& head) {
    Node* previous = nullptr;
    Node* current = head;

    while (current) {
        Node* nextOriginal = current->next;
        if (current->value % 2 == 0 && current->value != 2) {
            if (previous) {
                previous->next = nextOriginal;
            } else {
                head = nextOriginal;
            }
            delete current;
        } else {
            previous = current;
            if (isPrime(current->value)) {
                Node* copy = new Node{current->value, nextOriginal};
                current->next = copy;
                previous = copy;
            }
        }
        // Продолжаем с исходного узла, пропуская только что вставленную копию.
        current = nextOriginal;
    }
}

void clearList(Node*& head) {
    while (head) {
        Node* next = head->next;
        delete head;
        head = next;
    }
}

int main() {
    std::string line;
    std::getline(std::cin, line);
    std::istringstream input(line);
    Node* head = nullptr;
    Node* tail = nullptr;
    bool hasThree = false;

    int value;
    while (input >> value) {
        if (value <= 0) {
            clearList(head);
            return 1;
        }
        Node* node = new Node{value, nullptr};
        if (tail) {
            tail->next = node;
        } else {
            head = node;
        }
        tail = node;
        if (startsWithThree(value)) {
            hasThree = true;
        }
    }

    if (hasThree) {
        removeEvensAndDuplicatePrimes(head);
    } else {
        sortByLastDigit(head);
    }

    for (Node* node = head; node; node = node->next) {
        if (node != head) {
            std::cout << ' ';
        }
        std::cout << node->value;
    }
    std::cout << '\n';
    clearList(head);
    return 0;
}
