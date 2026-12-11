#include <iostream>
#include <string>
#include <vector>
#include <cstdlib>
using namespace std;

struct Property
{
    string name;
    int cost;
    string owner;
    Property* next;

    Property(string n, int c) : name(n), cost(c), owner(""), next(nullptr)
    {
    }
};

class LinkedList
{
public:
    Property* head = nullptr;
    Property* tail = nullptr;
    int size = 0;
    bool circular = false;

    ~LinkedList()
    {
        if (circular && tail)
            tail->next = nullptr;
        while (head)
        {
            Property* tmp = head;
            head = head->next;
            delete tmp;
        }
    }

    void add(const string& name, int cost)
    {
        Property* node = new Property(name, cost);
        if (!head)
        {
            head = tail = node;
        }
        else
        {
            tail->next = node;
            tail = node;
        }
        if (circular)
            tail->next = head;
        size++;
    }

    Property* search(const string& name)
    {
        Property* cur = head;
        for (int i = 0; i < size; i++, cur = cur->next)
        {
            if (cur->name == name)
                return cur;
        }
        return nullptr;
    }

    bool remove(const string& name)
    {
        Property* prev = nullptr;
        Property* cur = head;
        for (int i = 0; i < size; i++, prev = cur, cur = cur->next)
        {
            if (cur->name != name)
                continue;
            if (!prev)
                head = cur->next;
            else
                prev->next = cur->next;
            if (cur == tail)
                tail = prev;
            delete cur;
            size--;
            if (size == 0)
                head = tail = nullptr;
            else if (circular)
                tail->next = head;
            return true;
        }
        return false;
    }

    void makeCircular()
    {
        if (tail)
            tail->next = head;
        circular = true;
    }

    void print() const
    {
        Property* cur = head;
        for (int i = 0; i < size; i++, cur = cur->next)
        {
            cout << "  " << i << ". " << cur->name << " ($" << cur->cost << ") owner: "
                 << (cur->owner.empty() ? "none" : cur->owner) << "\n";
        }
    }
};

void testLinkedList()
{
    cout << "Part 1: Linked List Test\n";
    LinkedList list;
    list.add("A", 10);
    list.add("B", 20);
    list.add("C", 30);
    cout << "After adding A, B, C:\n";
    list.print();

    cout << "Search B: " << (list.search("B") ? "found" : "not found") << "\n";
    cout << "Search Z: " << (list.search("Z") ? "found" : "not found") << "\n";

    cout << "Remove B: " << (list.remove("B") ? "removed" : "not found") << "\n";
    cout << "Remove Z: " << (list.remove("Z") ? "removed" : "not found") << "\n";
    cout << "After removals:\n";
    list.print();
    cout << "\n";
}

struct Player
{
    string name;
    int money;
    Property* position;
};

int main()
{
    srand(42);

    testLinkedList();

    cout << "Part 2: Monopoly\n";
    LinkedList board;
    board.add("GO", 0);
    board.add("Mediterranean Ave", 60);
    board.add("Baltic Ave", 60);
    board.add("Oriental Ave", 100);
    board.add("Vermont Ave", 100);
    board.add("St. Charles Place", 140);
    board.add("States Ave", 140);
    board.add("Virginia Ave", 160);
    board.add("St. James Place", 180);
    board.add("Tennessee Ave", 180);
    board.add("Park Place", 350);
    board.add("Boardwalk", 400);
    board.makeCircular();

    vector<Player> players =
    {
        {"Alice", 1500, board.head},
        {"Bob",   1500, board.head}
    };

    const int TURNS = 12;
    for (int turn = 1; turn <= TURNS; turn++)
    {
        Player& p = players[(turn - 1) % players.size()];
        int roll = rand() % 6 + 1;
        for (int i = 0; i < roll; i++)
            p.position = p.position->next;

        cout << "Turn " << turn << ": " << p.name << " rolled " << roll
             << " and landed on " << p.position->name << ". ";

        if (p.position->cost == 0)
        {
            cout << "Nothing to buy here.\n";
        }
        else if (p.position->owner.empty())
        {
            if (p.money >= p.position->cost)
            {
                p.money -= p.position->cost;
                p.position->owner = p.name;
                cout << "Bought it for $" << p.position->cost << ".\n";
            }
            else
            {
                cout << "Can't afford it.\n";
            }
        }
        else if (p.position->owner == p.name)
        {
            cout << "Already owns it.\n";
        }
        else
        {
            cout << "Owned by " << p.position->owner << ", cannot buy.\n";
        }
    }

    return 0;
}