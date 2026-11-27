#include <std_lib_facilities.h>

// ---------- Токены ----------

struct Token {
    char kind;
    double value;
    string name;

    Token(char ch) : kind{ch}, value{0} {}
    Token(char ch, double val) : kind{ch}, value{val} {}
    Token(char ch, string id) : kind{ch}, name{id} {}
};

class Token_stream {
    bool full{false};
    Token buffer{'\0'};

  public:
    Token_stream() {}
    Token get();
    void putback(Token t);
    void ignore(char c);
};

void Token_stream::putback(Token t) {
    if (full)
        error("putback() into a full buffer");
    buffer = t;
    full = true;
}

constexpr char quit = 'q';
constexpr char print = ';';
constexpr char number = '8';
constexpr char name = 'a';
constexpr char let = 'L';

constexpr char op_and = '&';  // обычное and
constexpr char op_or = '|';   // обычное or
constexpr char op_xor = '^';  // обычное xor
constexpr char op_not = '!';  // обычное not
constexpr char op_band = 'A'; // побитовое and
constexpr char op_bor = 'O';  // побитовое or
constexpr char op_bxor = 'X'; // побитовое xor
constexpr char op_bnot = 'N'; // побитовое not

const string prompt = "> ";
const string result = "= ";
const string declkey = "let";
const string quitkey = "quit";

Token Token_stream::get() {
    if (full) {
        full = false;
        return buffer;
    }

    char ch;
    cin >> ch;

    switch (ch) {
    case '(':
    case ')':
    case '=':
    case print:
        return Token{ch};

    case '.':
    case '0':
    case '1':
    case '2':
    case '3':
    case '4':
    case '5':
    case '6':
    case '7':
    case '8':
    case '9': {
        cin.putback(ch);
        double val;
        cin >> val;
        return Token{number, val};
    }

    default:
        if (isalpha(ch)) {
            string s;
            s += ch;
            while (cin.get(ch) && (isalpha(ch) || isdigit(ch)))
                s += ch;
            cin.putback(ch);

            if (s == declkey)
                return Token{let};
            if (s == quitkey)
                return Token{quit};

            // Логические операции
            if (s == "and")
                return Token{op_and};
            if (s == "or")
                return Token{op_or};
            if (s == "xor")
                return Token{op_xor};
            if (s == "not")
                return Token{op_not};

            // Побитовые операции
            if (s == "band")
                return Token{op_band};
            if (s == "bor")
                return Token{op_bor};
            if (s == "bxor")
                return Token{op_bxor};
            if (s == "bnot")
                return Token{op_bnot};

            return Token{name, s};
        }
        error("bad token");
    }
}

void Token_stream::ignore(char c) {
    if (full && c == buffer.kind) {
        full = false;
        return;
    }
    full = false;

    for (char ch; cin >> ch;)
        if (ch == c)
            return;
}

// Переменные

struct Variable {
    string name;
    double value;
    Variable(string n, double v) : name{n}, value{v} {}
};

vector<Variable> var_table;

double get_value(const string &s) {
    for (const auto &var : var_table)
        if (var.name == s)
            return var.value;
    error("get: undefined name ", s);
}

void set_value(const string &s, double d) {
    for (auto &var : var_table)
        if (var.name == s) {
            var.value = d;
            return;
        }
    error("set: undefined name ", s);
}

bool is_declared(const string &s) {
    for (const auto &var : var_table)
        if (var.name == s)
            return true;
    return false;
}

double define_name(const string &var, double val) {
    if (is_declared(var))
        error(var, " declared twice");
    var_table.push_back(Variable{var, val});
    return val;
}

Token_stream ts;

double expression();

bool to_bool(double d) { return d != 0.0; }

long long to_int(double d) { return static_cast<long long>(d); }

double primary() {
    Token t = ts.get();
    switch (t.kind) {
    case '(': {
        double d = expression();
        t = ts.get();
        if (t.kind != ')')
            error("')' expected");
        return d;
    }

    case number:
        return t.value;

    case name:
        return get_value(t.name);

    case op_not:
        return to_bool(primary()) ? 0.0 : 1.0;

    case op_bnot:
        return static_cast<double>(~to_int(primary()));

    case '-':
        return -primary();
    case '+':
        return +primary();

    default:
        error("primary expected");
    }
}

double term() {
    double left = primary();

    while (true) {
        Token t = ts.get();

        switch (t.kind) {
        case op_and: {                // логическое and
            double right = primary(); // Всегда считываем правую часть
            left = (to_bool(left) && to_bool(right)) ? 1.0 : 0.0;
            break;
        }
        case op_band: // побитовое and
            left = static_cast<double>(to_int(left) & to_int(primary()));
            break;

        default:
            ts.putback(t);
            return left;
        }
    }
}

double expression() {
    double left = term();

    while (true) {
        Token t = ts.get();

        switch (t.kind) {
        case op_or: {              // логическое or
            double right = term(); // Всегда считываем правую часть
            left = (to_bool(left) || to_bool(right)) ? 1.0 : 0.0;
            break;
        }
        case op_bor: { // побитовое or
            double right = term();
            left = static_cast<double>(to_int(left) | to_int(right));
            break;
        }
        case op_xor: { // логическое xor
            double right = term();
            left = (to_bool(left) != to_bool(right)) ? 1.0 : 0.0;
            break;
        }
        case op_bxor: { // побитовое xor
            double right = term();
            left = static_cast<double>(to_int(left) ^ to_int(right));
            break;
        }

        default:
            ts.putback(t);
            return left;
        }
    }
}

double declaration() {
    Token t = ts.get();
    if (t.kind != name)
        error("name expected in declaration");

    string var = t.name;
    if (is_declared(var))
        error(var, " declared twice");

    t = ts.get();
    if (t.kind != '=')
        error("'=' missing in declaration of ", var);

    return define_name(var, expression());
}

void clean_up_mess() { ts.ignore(print); }

double statement() {
    Token t = ts.get();
    switch (t.kind) {
    case let:
        return declaration();
    default:
        ts.putback(t);
        return expression();
    }
}

void calculate() {
    while (true)
        try {
            cout << prompt;
            Token t = ts.get();
            while (t.kind == print)
                t = ts.get();
            if (t.kind == quit)
                return;

            ts.putback(t);
            double val = statement();

            Token t2 = ts.get();
            if (t2.kind == print) {
                cout << result << val << endl;
            } else {
                ts.putback(t2);
                ts.ignore(print);
            }
        } catch (runtime_error &e) {
            cerr << e.what() << endl;
            clean_up_mess();
        }
}

int main() try {
    define_name("true", 1);
    define_name("false", 0);

    calculate();
} catch (exception &e) {
    cerr << "exception: " << e.what() << endl;
    return 1;
} catch (...) {
    cerr << "Oops, unknown exception" << endl;
    return 2;
}