#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <unordered_map>
#include <stdexcept>
using namespace std;

// Очень надеюсь что к чему то обучился

class Document {
public:
    enum class Status { Available, Borrowed };

protected:
    string id_;
    string title_;
    int year_;
    vector<string> authors_;
    Status status_;

public:
    Document(const string& id, const string& title, int year, const vector<string>& authors)
        : id_(id), title_(title), year_(year), authors_(authors), status_(Status::Available) {
    }

    virtual ~Document() = default;

    const string& getId() const { return id_; }
    Status getStatus() const { return status_; }
    void setStatus(Status s) { status_ = s; }

    virtual void printDescription() const = 0;

};

class Book : public Document {
private:
    string isbn_;

public:
    Book(const string& id, const string& title, int year, const vector<string>& authors, const string& isbn)
        : Document(id, title, year, authors), isbn_(isbn) {
    }

    void printDescription() const override {
        cout << "Книга: " << title_ << "\n"
            << "ID (ISBN): " << isbn_ << "\n"
            << "Год: " << year_ << "\n"
            << "Авторы: ";
        for (const auto& author : authors_) cout << author << "; ";
        cout << "\nСтатус: " << (status_ == Status::Available ? "Доступна" : "Взята") << "\n";
    }
};

class Magazine : public Document {
private:
    int issueNumber_;

public:
    Magazine(const string& id, const string& title, int year, const vector<string>& authors, int issueNumber)
        : Document(id, title, year, authors), issueNumber_(issueNumber) {
    }

    void printDescription() const override {
        cout << "Журнал: " << title_ << "\n"
            << "ID (ISSN): " << id_ << "\n"
            << "Год: " << year_ << "\n"
            << "Номер выпуска: " << issueNumber_ << "\n"
            << "Авторы: ";
        for (const auto& author : authors_) cout << author << "; ";
        cout << "\nСтатус: " << (status_ == Status::Available ? "Доступен" : "Взята") << "\n";
    }
};

class Article : public Document {
private:
    string uuid_;

public:
    Article(const string& id, const string& title, int year, const vector<string>& authors, const string& uuid)
        : Document(id, title, year, authors), uuid_(uuid) {
    }

    void printDescription() const override {
        cout << "Статья: " << title_ << "\n"
            << "ID (UUID): " << uuid_ << "\n"
            << "Год: " << year_ << "\n"
            << "Авторы: ";
        for (const auto& author : authors_) cout << author << "; ";
        cout << "\nСтатус: " << (status_ == Status::Available ? "Доступна" : "Взята") << "\n";
    }
};

class LibraryException : public exception {
private:
    std::string message_;
public:
    explicit LibraryException(const string& msg) : message_(msg) {}
    const char* what() const noexcept override {
        return message_.c_str();
    }
};

class Library {
private:
    unordered_map<string, unique_ptr<Document>> documents_;

public:
    void addDocument(unique_ptr<Document> doc) {
        const std::string& id = doc->getId();
        if (documents_.find(id) != documents_.end()) {
            throw LibraryException("Документ с таким ID уже существует: " + id);
        }
        documents_[id] = move(doc);
    }

    void borrowDocument(const string& id) {
        auto it = documents_.find(id);
        if (it == documents_.end()) {
            throw LibraryException("Документ не найден: " + id);
        }
        if (it->second->getStatus() == Document::Status::Borrowed) {
            throw LibraryException("Документ уже взят: " + id);
        }
        it->second->setStatus(Document::Status::Borrowed);
    }

    void returnDocument(const string& id) {
        auto it = documents_.find(id);
        if (it == documents_.end()) {
            throw LibraryException("Документ не найден: " + id);
        }
        if (it->second->getStatus() == Document::Status::Available) {
            throw LibraryException("Документ не взят: " + id);
        }
        it->second->setStatus(Document::Status::Available);
    }

    void printDocumentInfo(const string& id) const {
        auto it = documents_.find(id);
        if (it == documents_.end()) {
            cout << "Документ не найден: " << id << "\n";
            return;
        }
        it->second->printDescription();
    }
};

int main() {
    setlocale(LC_ALL, "ru");
    Library lib;

    try {
        lib.addDocument(make_unique<Book>("978-3-16-148410-0", "Я помню чудное мгновение", 1865, vector<string>{"Чингиз Айтматов"}, "978-3-16-148410-0"));
        lib.addDocument(make_unique<Magazine>("ISSN1234", "Вечерний Бишкек", 1965, vector<string>{"Тургенев"}, 5));
        lib.addDocument(make_unique<Article>("UUID-1234", "Муму", 1852, vector<string>{"Александр Сергеевич Пушкин"}, "UUID-1234"));

       

        lib.printDocumentInfo("978-3-16-148410-0");
        lib.printDocumentInfo("ISSN1234");
        lib.printDocumentInfo("UUID-1234");

        lib.borrowDocument("978-3-16-148410-0");
        lib.printDocumentInfo("978-3-16-148410-0");

      

    }
    catch (const LibraryException& ex) {
        cerr << "Ошибка: " << ex.what() << "\n";
    }

    return 0;
}