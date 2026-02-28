#include <iostream>
#include <string>
#include <cassert>
using namespace std;

template <class E>
class ArrayQueue {
    private:
    E* storage;
    int storage_length;
    int m_count;
    int front;
    int back;

    void make_space() {
        E* storage2 = new E[storage_length + 1];
        for (int i=0; i < storage_length; i++) {
            int index = (front + i) % storage_length;
            assert(0 <= index and index < storage_length);
            storage2[i] = storage[index];
        }
        front = 0;
        back = storage_length - 1;
        delete [] storage;
        storage = storage2;
        storage_length++;
    }

    public:
    ArrayQueue() {
        storage = new E[5];
        storage_length = 5;
        m_count = 0;
        front = 3;
        back = 2;
    }

    ~ArrayQueue() {
        delete [] storage;
    }

    int count() {
        return m_count;
    }

    bool is_empty() {
        return (count() == 0);
    }

    E dequeue() {
        assert(count() > 0);
        int old_front = front;
        front = (front + 1) % storage_length;
        assert(0 <= old_front and old_front < storage_length);
        m_count--;
        return storage[old_front];
    }

    void enqueue(E x) {
        if (count() == storage_length) {
            make_space();
        }
        back = (back + 1) % storage_length;
        assert(0 <= back and back < storage_length);
        m_count++;
        storage[back] = x;
    }
};

template <class E>
struct Node {
    E value;
    Node<E>* next;
    Node(E v, Node* n) {
        value = v;
        next = n;
    }
};

template <class E>
class LinkedStack {
    private:
    Node<E>* head;
    int m_count;

    public:
    LinkedStack() {
        head = nullptr;
        m_count = 0;
    }

    ~LinkedStack() {
        Node<E>* current = head;
        while (current != nullptr) {
            Node<E>* todelete = current;
            current = current->next;
            delete todelete;
        }
    }

    void push(E x) {
        Node<E>* old_head = head;
        head = new Node<E>(x, old_head);
        m_count++;
    }

    E pop() {
        Node<E>* old_head = head;
        assert(head != nullptr);
        head = head->next;
        E ret = old_head->value;
        delete old_head;
        m_count--;
        return ret;
    }

    int count() {
        return m_count;
    }

    bool is_empty() {
        return (head == nullptr);
    }
};

bool is_operator(string t) {
        return (t == "+" or t == "-" or t == "*" or t == "^");
}

int operators_preced(const string& op) {
        if (op == "^") {
                return 3;
        }
        if (op == "*" or op == "/") {
                return 2;
        }
        if (op == "+" or op == "-") {
                return 1;
        }
        return 0;
}

bool should_pop_before(const string& t, const string& n) {
        int top = operators_preced(t);
        int next = operators_preced(n);

        if (n == "^") {
                if (top > next) {
                        return true;
                }
                return false;
        }
        if (top >= next) {
                return true;
        }
        return false;
}

string strip_leading_zeros (string s) {
        int i = 0;
        string ret = "";
        while (s[i] == '0') {
                if (s[i+1] == '\0') {
                        break;
                }
                i++;
        }
        while (s[i] != '\0') {
                ret += s[i];
                i++;
        }
        return ret;
}

string add(string x, string y) {
        string X = strip_leading_zeros(x);
        string Y = strip_leading_zeros(y);
        int lengthX = 0;
        int lengthY = 0;
        int carry = 0;

        while (X[lengthX] != '\0') {
                lengthX++;
        }
        while (Y[lengthY] != '\0') {
                lengthY++;
        }

        int i = lengthX-1;
        int j = lengthY-1;
        string ans = "";

        while (i >= 0 or j >= 0 or carry > 0) {
                int digitX = 0;
                int digitY = 0;

                if (i >= 0) {
                        digitX = X[i] - '0';
                }
                if (j >= 0) {
                        digitY = Y[j] - '0';
                }

                int sum = digitX + digitY + carry;
                int numb = sum % 10;
                carry = sum / 10;
                ans = char('0' + numb) + ans;
                i--;
                j--;
        }
        return strip_leading_zeros(ans);
}

bool less_than_big(const string& x, const string& y) {
        string X = strip_leading_zeros(x);
        string Y = strip_leading_zeros(y);

        int lengthX = 0;
        int lengthY = 0;
        while (X[lengthX] != '\0') {
                lengthX++;
        }
        while (Y[lengthY] != '\0') {
                lengthY++;
        }
        if (lengthX < lengthY) {
                return true;
        }
        if (lengthX > lengthY) {
                return false;
        }

        int i = 0;
        while (i < lengthX) {
                if (X[i] < Y[i]) {
                        return true;
                }
                if (X[i] > Y[i]) {
                        return false;
                }
                i++;
        }
        return false;
}

string subtract(string x, string y) {
        string X = strip_leading_zeros(x);
        string Y = strip_leading_zeros(y);
        int borrow = 0;
        int lengthX = 0;
        int lengthY = 0;

        while (X[lengthX] != '\0') {
                lengthX++;
        }
        while (Y[lengthY] != '\0') {
                lengthY++;
        }

        int i = lengthX - 1;
        int j = lengthY - 1;
        string ans = "";
        while (i >= 0) {
                int digitX = (X[i] - '0') - borrow;
                int digitY = 0;
                if (j >= 0) {
                        digitY = (Y[j] - '0');
                }

                if (digitX < digitY) {
                        digitX += 10;
                        borrow = 1;
                }
                else {
                        borrow = 0;
                }

                int numb = digitX - digitY;
                ans = char('0' + numb) + ans;
                i--;
                j--;
        }
        return strip_leading_zeros(ans);
}



string mul_one_numb(string x, int numb) {
    x = strip_leading_zeros(x);

    if (numb == 0) {
            return "0";
    }

    int length_x = 0;
    while (x[length_x] != '\0') {
            length_x++;
    }

    int i = length_x - 1;
    int carry = 0;
    string ans = "";

    while (i >= 0 || carry > 0) {
        int digitX = 0;
        if (i >= 0) {
                digitX = x[i] - '0';
        }

        int prod = digitX * numb + carry;

        int newDigit = prod % 10;
        carry = prod / 10;

        ans = char('0' + newDigit) + ans;

        i--;
    }

    return strip_leading_zeros(ans);
}

string multi(string x, string y) {
        x = strip_leading_zeros(x);
        y = strip_leading_zeros(y);

        if (x == "0" and y == "0") {
                return "0";
        }

        int length_y = 0;
        while (y[length_y] != '\0') {
                length_y++;
        }
        string ans = "0";
        int zeros = 0;

        for (int j = length_y - 1; j >= 0; j--) {
                int numb = y[j] - '0';
                string row = mul_one_numb(x, numb);
                for (int z = 0; z < zeros; z++) {
                        row += '0';
                }
                ans = add(ans, row);
                zeros++;
        }
        return strip_leading_zeros(ans);
}

int small_to_int(const string& a) {
        string s = strip_leading_zeros(a);
        int x = 0;
        int i = 0;
        int lengthS = 0;
        while (s[lengthS] != '\0') {
                lengthS++;
        }

        while (i < lengthS) {
                x = x * 10 + (s[i]-'0');
                i++;
        }
        return x;
}

string exponential(const string& b, int exp) {
        string base = strip_leading_zeros(b);
        string ans = "1";

        int i = 0;
        while (i < exp) {
                ans = multi(ans, base);
                i++;
        }
        return ans;
}

void read_infix_tokens(ArrayQueue<string>& infix) {
        string token;
        while (cin >> token) {
                if (token == "=") {
                        break;
                }
                infix.enqueue(token);
        }
}

void convert_to_postfix(ArrayQueue<string>& infix, ArrayQueue<string>& postfix) {
        LinkedStack<string> operators;
        while (!infix.is_empty()) {
                string token = infix.dequeue();
                if (!is_operator(token)) {
                        postfix.enqueue(token);
                }
                else {
                        while(!operators.is_empty()) {
                                string top = operators.pop();

                                if (should_pop_before(top, token)) {
                                        postfix.enqueue(top);
                                }
                                else {
                                        operators.push(top);
                                        break;
                                }
                        }
                        operators.push(token);
                }
        }
        while (!operators.is_empty()) {
                postfix.enqueue(operators.pop());
        }
}

void output(ArrayQueue<string>& postfix) {
        ArrayQueue<string> temp;
        cout << "Postfix: ";
        while (!postfix.is_empty()) {
                string t = postfix.dequeue();
                cout << t << " ";
                temp.enqueue(t);
        }
        cout << endl;

        while (!temp.is_empty()) {
                postfix.enqueue(temp.dequeue());
        }
}

string eval_postfix(ArrayQueue<string>& postfix) {
    LinkedStack<string> vals;

    while (!postfix.is_empty()) {
        string token = postfix.dequeue();

        if (!is_operator(token)) {
            vals.push(strip_leading_zeros(token));
        } else {
            assert(!vals.is_empty());
            string b = vals.pop();
            assert(!vals.is_empty());
            string a = vals.pop();

            if (token == "+") {
                vals.push(add(a, b));
            }
            else if (token == "-") {
                if (less_than_big(a, b)) {
                    return "Error, negative encountered";
                }
                vals.push(subtract(a, b));
            }
            else if (token == "*") {
                vals.push(multi(a, b));
            }
            else if (token == "^") {
                int exp = small_to_int(b);
                vals.push(exponential(a, exp));
            }
            else {
                assert(false);
            }
        }
    }

    assert(!vals.is_empty());
    return vals.pop();
}
int main(){
        string token;
        ArrayQueue<string> infix;
        ArrayQueue<string> postfix;

        read_infix_tokens(infix);
        convert_to_postfix(infix, postfix);
        output(postfix);
        string ans = eval_postfix(postfix);
        cout << "Result: " << ans << endl;

        return 0;
}
