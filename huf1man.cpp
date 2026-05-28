#include <iostream>
#include <string>
#include <queue>
#include <unordered_map>

using namespace std;

// Узел дерева
struct Node {
    char ch;
    int freq;
    Node *left, *right;
};

// Создание нового узла
Node* getNode(char ch, int freq, Node* left, Node* right) {
    Node* node = new Node();
    node->ch = ch;
    node->freq = freq;
    node->left = left;
    node->right = right;
    return node;
}

// Компаратор для приоритетной очереди
struct comp {
    bool operator()(Node* l, Node* r) {
        return l->freq > r->freq;
    }
};

// Построение кодов Хаффмана
void encode(Node* root, string str, unordered_map<char, string> &huffmanCode) {
    if (root == nullptr) return;

    if (!root->left && !root->right) {
        huffmanCode[root->ch] = str;
        return;
    }

    encode(root->left, str + "0", huffmanCode);
    encode(root->right, str + "1", huffmanCode);
}

// Декодирование
void decode(Node* root, int &index, const string &str) {
    if (root == nullptr) return;

    if (!root->left && !root->right) {
        cout << root->ch;
        return;
    }

    index++;
    if (index >= (int)str.size()) return;

    if (str[index] == '0')
        decode(root->left, index, str);
    else
        decode(root->right, index, str);
}

// Основная функция построения дерева Хаффмана
void buildHuffmanTree(string text) {
    if (text.empty()) {
        cout << "Текст пустой!\n";
        return;
    }

    // Подсчёт частоты символов
    unordered_map<char, int> freq;
    for (char ch : text) {
        freq[ch]++;
    }

    // Приоритетная очередь
    priority_queue<Node*, vector<Node*>, comp> pq;

    for (auto& pair : freq) {
        pq.push(getNode(pair.first, pair.second, nullptr, nullptr));
    }

    // Построение дерева
    while (pq.size() != 1) {
        Node *left = pq.top(); pq.pop();
        Node *right = pq.top(); pq.pop();

        Node* newNode = getNode('\0', left->freq + right->freq, left, right);
        pq.push(newNode);
    }

    Node* root = pq.top();

    // Генерация кодов
    unordered_map<char, string> huffmanCode;
    encode(root, "", huffmanCode);

    cout << "\nКоды Хаффмана:\n";
    for (auto& pair : huffmanCode) {
        cout << pair.first << " : " << pair.second << '\n';
    }

    cout << "\nИсходная строка:\n" << text << '\n';

    // Кодирование
    string encoded = "";
    for (char ch : text) {
        encoded += huffmanCode[ch];
    }

    cout << "\nЗакодированная строка:\n" << encoded << '\n';

    // Декодирование
    cout << "\nДекодированная строка:\n";
    int index = -1;
    while (index < (int)encoded.size() - 1) {
        decode(root, index, encoded);
    }
    cout << "\n";
}

int main() {
    string text;

    cout << "Введите текст для кодирования Хаффмана:\n";
    getline(cin, text);     

    if (text.empty()) {
        cout << "Вы ввели пустую строку!\n";
        return 0;
    }

    buildHuffmanTree(text);

    return 0;
}