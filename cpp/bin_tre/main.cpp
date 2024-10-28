#include <iostream>
#include <queue>
#include <fstream>
#include <sstream>

using namespace std;

int total_strings = 0;

struct ListNode {
    int data;
    ListNode* next;
    ListNode(int d) : data(d), next(nullptr) {}
};

struct MyList {
    ListNode* head;
    MyList() : head(nullptr) {}

    static ListNode* create_list(const int data) {
        auto* newNode = new ListNode(data);
        newNode->next = newNode;
        return newNode;
    }

    void push_back(const int data) {
        if (head == nullptr) {
            head = create_list(data);
        } else {
            auto* newNode = new ListNode(data);
            ListNode* temp = head;
            while (temp->next != head) {
                temp = temp->next;
            }
            temp->next = newNode;
            newNode->next = head;
        }
    }

    void print_list() const {
        if (head == nullptr) {
            return;
        }
        ListNode* temp = head;
        do {
            cout << temp->data << " ";
            temp = temp->next;
        } while (temp != head);
        cout << "\n";
    }

    int count_list() const {
        if (head == nullptr) {
            return 0;
        }
        int count = 1;
        ListNode* temp = head;
        while (temp->next != head) {
            temp = temp->next;
            count++;
        }
        return count;
    }

    void delete_by_value(const int key) {
        if (head == nullptr) {
            return;
        }
        else if (head->next == head) {
            delete head;
            head = nullptr;
            return;
        }
        ListNode* temp = head;
        ListNode* prev = nullptr;
        int count = count_list();
        while (temp->data == key) {
            prev = temp;
            temp = temp->next;
            delete prev;
            count--;
        }
        if (count == 0) {
            head = nullptr;
            return;
        }
        head = temp;
        for (int i = 1; i < count; i++) {
            if (temp->next->data == key) {
                prev = temp->next;
                temp->next = prev->next;
                delete prev;
            } else {
                temp = temp->next;
            }
        }
        temp->next = head;
    }

};


struct total_info {
    string name;
    string surname;
    string patronymic;
    int pass_series;
    int pass_num;

    bool operator<(const total_info& key) const {
        if (name != key.name)
            return name < key.name;
        if (surname != key.surname)
            return surname < key.surname;
        if (patronymic != key.patronymic)
            return patronymic < key.patronymic;
        if (pass_series != key.pass_series)
            return pass_series < key.pass_series;
        if (pass_num != key.pass_num)
            return pass_num < key.pass_num;
    }

    bool operator==(const total_info& key) const {
        if (name == key.name && surname == key.surname && patronymic == key.patronymic && pass_series == key.pass_series && pass_num == key.pass_num)
            return true;
        return false;
    }
};

struct Node {
    total_info key;
    int height;
    MyList curr_list;
    Node* right;
    Node* left;
    Node(total_info info) : key(info), height(1), right(nullptr), left(nullptr) {
        curr_list.push_back(total_strings);
    }
};

int get_height(Node*& root) {
    if (root == nullptr)
        return 0;
    return root->height;
}

void update_height(Node*& root) {
    root->height = max(get_height(root->left), get_height(root->right)) + 1;
}

int get_balance_factor(Node*& root) {
    return (get_height(root->right) - get_height(root->left));
}


Node* rotate_right(Node* root) {
    Node* temp = root->left;
    root->left = temp->right;
    temp->right = root;
    update_height(root);
    update_height(temp);
    return temp;
}

Node* rotate_left(Node* root) {
    Node* temp = root->right;
    root->right = temp->left;
    temp->left = root;
    update_height(root);
    update_height(temp);
    return temp;
}

Node* choice_of_rotes(Node*& root) {
    if (get_balance_factor(root) == 2) {
        if (get_balance_factor(root->right) < 0)
            root->right = rotate_right(root->right);
        return rotate_left(root);
    }
    if (get_balance_factor(root) == -2) {
        if (get_balance_factor(root->left) > 0)
            root->left = rotate_left(root->left);
        return rotate_right(root);
    }
    return root;
}

void insert(Node*& root, const total_info& key) {
    if (root == nullptr) {
        total_strings++;
        root = new Node(key);
        return;
    }
    if (key < root->key)
        insert(root->left, key);
    else if (root->key < key)
        insert(root->right, key);
    else {
        root->curr_list.push_back(++total_strings);
    }
    update_height(root);
    root = choice_of_rotes(root);
}

void search(Node *&root, const total_info& key) {
    if (root == nullptr)
        return;
    else if (key == root->key) {
        cout << "The node WAS found in the tree.\n";
        return;
    }
    if (key < root->key)
        search(root->left, key);
    else if (root->key < key)
        search(root->right, key);
    cout << "The node WASN'T found in the tree.\n";
}

Node* find_min_node(Node* node) {
    if (node->left == nullptr)
        return node;
    return find_min_node(node->left);
}

Node* delete_min_node(Node*& root) {
    if (root->left == nullptr) {
        return root->right;
    }
    return delete_min_node(root->left);
}

Node* delete_node(Node*& root, total_info key, int string_number) {
    if (root == nullptr)
        return nullptr;
    if (key < root->key)
        root->left = delete_node(root->left, key, string_number);
    else if (root->key < key)
        root->right = delete_node(root->right, key, string_number);
    else {
        Node* left = root->left;
        Node* right = root->right;
        if (root->curr_list.count_list() > 1) {
            root->curr_list.delete_by_value(string_number);
        } else {
            delete root;
            root = nullptr;
            if (left == nullptr)
                return right;
            else if (right == nullptr)
                return left;
            else {
                Node* min = find_min_node(right);
                min->right = delete_min_node(right);
                min->left = left;
                return choice_of_rotes(min);
            }
        }
    }
    return choice_of_rotes(root);
}


void left_right_print(Node*& root) {
    if (root == nullptr)
        return;

    left_right_print(root->left);
    cout << "All string with this data: "; root->curr_list.print_list();
    cout << root->key.surname << " " << root->key.name << " " << root->key.patronymic << "\n";
    cout << root->key.pass_series << " " << root->key.pass_num << "\n"; cout << "\n";
    left_right_print(root->right);
}

void right_left_print(Node*& root) {
    if (root == nullptr)
        return;
    right_left_print(root->right);
    cout << "All string with this data: "; root->curr_list.print_list();
    cout << root->key.surname << " " << root->key.name << " " << root->key.patronymic << "\n";
    cout << root->key.pass_series << " " << root->key.pass_num << "\n";
    cout << "\n";
    right_left_print(root->left);
}



void delete_tree(Node *&root) {
    if (root == nullptr)
        return;
    delete_tree(root->right);
    delete_tree(root->left);
    delete root;
    root = nullptr;
}

bool fio_checker(total_info& current_name) {
    if (current_name.name.size() <= 1 || current_name.surname.size() <= 1 || current_name.patronymic.size() <= 1)
        return false;
    string full_name = current_name.name + current_name.surname + current_name.patronymic;
    for (auto i : full_name) {
        if (!isalpha(i))
            return false;
    }
    return true;
}

bool passport_checker(total_info& current_number) {
    if (1000 <= current_number.pass_series && current_number.pass_series <= 9999 && 100000 <= current_number.pass_num && current_number.pass_num <= 999999)
        return true;
    return false;
}

void files_parser(Node*& root, fstream& file_input) {
    if (!file_input.is_open())
        return;
    string curr;
    while (getline(file_input, curr)) {
        istringstream this_line(curr);
        total_info info;
        this_line >> info.name >> info.surname >> info.patronymic >> info.pass_series >> info.pass_num;
        if (fio_checker(info) && passport_checker(info)) {
            insert(root, info);
        } else
            total_strings++;
    }
}

void printLevelOrder(Node* root, int field) {
    if (root == nullptr)
        return;
    queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        Node* node = q.front();
        cout << ' ' * field << node->key.name << field * ' ' << "\n";
        field /= 2;
        q.pop();
        if (node->left != nullptr) {
            q.push(node->left);
        }
        if (node->right != nullptr) {
            q.push(node->right);
        }
    }
}

void files_output(Node*& root, ofstream& file_output) {
    if (root == nullptr)
        return;
    files_output(root->left, file_output);
    ListNode* temp = root->curr_list.head;
    do {
        file_output << root->key.surname << " " << root->key.name << " " << root->key.patronymic << " " << root->key.pass_series << " " << root->key.pass_num << endl;
        temp = temp->next;
    } while (temp != root->curr_list.head);
    files_output(root->right, file_output);
}

bool error_cin_processing() {
    if (cin.fail()) {
        cin.clear();
        cin.ignore(100, '\n');
        return false;
    }
    return true;
}

total_info answer_checker() {
    total_info new_node; bool flag = true;
    while (flag) {
        cout << "What's your name? Type here: ";
        cin >> new_node.name;
        cout << endl;
        cout << "What's your surname? Type here: ";
        cin >> new_node.surname;
        cout << endl;
        cout << "What's your patronymic? Type here: ";
        cin >> new_node.patronymic;
        cout << endl;
        if (fio_checker(new_node))
            flag = false;
        else
            cout << "Incorrect ID. Name & surname & patronymic contains ONLY characters\n";
    }
    flag = true;

    while (flag) {
        error_cin_processing();
        cout << "What's your series passport? Type here: ";
        cin >> new_node.pass_series;
        cout << endl;
        cout << "What's your number passport? Type here: ";
        cin >> new_node.pass_num;
        cout << endl;
        if (passport_checker(new_node))
            flag = false;
        else
            cout << "Incorrect ID. Passport series ONLY 4 symbols and passport series ONLY 6 symbols.\n";
    }
    return new_node;
}

int main() {
    int answer = 0;
    Node *root;
    fstream file_input;

    cout << "Press '1' - to add your element to the tree\n"
            "Press '2' - to print all tree (left-right print)\n"
            "Press '3' - to print all tree (right-left print)\n"
            "Press '4' - to delete all the tree\n"
            "Press '5' - to find 1 element by key\n"
            "Press '6' - to delete 1 element by key and a string number\n"
            "Press '7' - to import all data from the file\n"
            "Press '8' - to export all data from the tree to the file\n";

    while (cout << "Your choice: " && cin >> answer && answer != -1) {
        total_info new_node;
        switch (answer) {
            case 1: {
                insert(root, answer_checker());
                break;
            }
            case 2: {
                cout << "Your total tree: \n";
                cout << endl;
                left_right_print(root);
                break;
            }
            case 3: {
                cout << "Your total tree: \n";
                cout << endl;
                right_left_print(root);
                break;
            }
            case 4: {
                cout << "Successfully! Your bin tree was deleted.\n";
                delete_tree(root);
                break;
            }
            case 5: {
                search(root, answer_checker());
                break;
            }
            case 6: {
                cout << "Enter your string number: "; cin >> answer; cout << "\n";
                delete_node(root, answer_checker(), answer);
                break;
            }
            case 7: {
                file_input.open("file.txt");
                cout << "Successfully. All files was imported to the bin tree.\n";
                files_parser(root, file_input);
                file_input.close();
                break;
            }
            case 8: {
                cout << "Successfully. All files was exported to the file.\n";
                ofstream file_output;
                file_output.open("file_output.txt", std::ofstream::out | std::ofstream::trunc);
                files_output(root, file_output);
                file_output.close();
                break;
            }
            case 9: {
                int field = 100;
                printLevelOrder(root, field);
                break;
            }
            case -1: {
                cout << "The program is closing...\n";
                break;
            }
            default: {
                cout << "Incorrect answer! Try again.\n";
                break;
            }
        }
    }
}