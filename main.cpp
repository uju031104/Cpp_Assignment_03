#include <iostream>
#include <string>
#include <algorithm>

/**********************************************/
/***************** Item Class *****************/
/**********************************************/

class Item
{
public:
    Item() {};
    Item(std::string name, int price);
    ~Item() {};

    void PrintInfo() const;
    std::string GetItemName() const;
    int GetItemPrice() const;

private:
    std::string name_;
    int price_;
};

Item::Item(std::string name, int price)
{
    this->name_ = name;
    this->price_ = price;
}

void Item::PrintInfo() const
{
    std::cout << "[이름: " << this->name_ << ", 가격: " << this->price_ << "G]" << std::endl;
}

std::string Item::GetItemName() const
{
    return this->name_;
}

int Item::GetItemPrice() const
{
    return this->price_;
}

/*********************************************/
/**compareItemsByPrice 함수의 위치가 매우 중요!**/
/*Item위에 두거나 더 아래면 Scope 문제가 발생한다**/
/*********************************************/

bool compareItemsByPrice(const Item &a, const Item &b)
{
    return a.GetItemPrice() < b.GetItemPrice();
};

/**************************************************/
/************ Inventory Class template ************/
/**************************************************/

template <typename T>
class Inventory
{
public:
    Inventory(int capacity = 10);
    Inventory(const Inventory<T> &other);
    ~Inventory();

    void AddItem(const T &item);
    void Assign(const Inventory<T> &other);
    void Resize(int new_capacity);
    void RemoveLastItem();
    void SortItems();

    int GetSize() const;
    int GetCapacity() const;
    void PrintAllItems() const;

private:
    T *pItems_;    // 아이템 객체 저장
    int capacity_; // 최대 저장 크기
    int size_;     // 현재 인벤토리 내의 아이템 개수
};

// 구현
template <typename T>
// Inventory<T>::Inventory(int capacity = 10)
// 위처럼 디폴트값 쓰면 왜 오류가 날까? -> 구현부에서 디폴트값 안써도 됨
Inventory<T>::Inventory(int capacity)
{
    this->capacity_ = capacity;
    if (capacity <= 0) // 저장 크기 최소 1은 보장
    {
        this->capacity_ = 1;
    }

    this->size_ = 0;                  // 생싱 시 인벤토리 내의 아이템 개수는 0
    this->pItems_ = new T[capacity_]; // 힙 메모리 영역에 할당
}

template <typename T>
Inventory<T>::Inventory(const Inventory<T> &other)
{
    capacity_ = other.capacity_;
    size_ = other.size_;
    pItems_ = new T[capacity_];
    for (int i = 0; i < size_; ++i)
    {
        pItems_[i] = other.pItems_[i];
    }
    std::cout << "인벤토리 복사 완료" << std::endl;
}

template <typename T>
Inventory<T>::~Inventory()
{
    delete[] pItems_;
    pItems_ = nullptr;
}

template <typename T>
void Inventory<T>::AddItem(const T &item)
{
    if (this->size_ == this->capacity_)
    {
        this->Resize(this->capacity_);
    }
    this->pItems_[this->size_] = item;
    this->size_ += 1;
}

template <typename T>
void Inventory<T>::Assign(const Inventory<T> &other)
{
    delete[] pItems_;
    pItems_ = nullptr;
    capacity_ = other.capacity_;
    size_ = other.size_;
    pItems_ = new T[capacity_];
    for (int i = 0; i < size_; ++i)
    {
        pItems_[i] = other.pItems_[i];
    }
    std::cout << "인벤토리 대입 완료" << std::endl;
}

template <typename T>
void Inventory<T>::Resize(int new_capacity)
{
    int expanded_capacity = this->capacity_ + new_capacity;
    T *expanded_pItems = new T[expanded_capacity];
    for (int i = 0; i < size_; ++i)
    {
        expanded_pItems[i] = pItems_[i];
    }
    delete[] this->pItems_;
    this->pItems_ = expanded_pItems;
    this->capacity_ = expanded_capacity;
    std::cout << "인벤토리 용량 확장완료" << std::endl;
}

template <typename T>
void Inventory<T>::RemoveLastItem()
{
    if (this->size_ == 0)
    {
        std::cout << "인벤토리가 비어있습니다!\n";
    }
    else
    {
        this->size_ -= 1;
    }
}

template <typename T>
void Inventory<T>::SortItems()
{
    std::sort(this->pItems_, this->pItems_ + this->size_, compareItemsByPrice);
}

template <typename T>
int Inventory<T>::GetSize() const
{
    return this->size_;
}

template <typename T>
int Inventory<T>::GetCapacity() const
{
    return this->capacity_;
}

template <typename T>
void Inventory<T>::PrintAllItems() const
{
    for (size_t i = 0; i < this->size_; ++i)
    {
        this->pItems_[i].PrintInfo();
    }
}

/**********************************************/
/******************** main ********************/
/**********************************************/

int main()
{
    // 1.아이템 4개를 만들고
    Item item1("대검", 10000);
    Item item2("방패", 5000);
    Item item3("포션", 500);
    Item item4("음식", 1000);

    // 2. 용량 3짜리 인벤토리에 아이템 4개를 넣어서 2배로 자동 확장 되는지 확인
    Inventory<Item> inventory(3);
    inventory.AddItem(item1);
    inventory.AddItem(item2);
    inventory.AddItem(item3);
    inventory.AddItem(item4);

    std::cout << "------------------------\n";
    std::cout << "인벤토리 총 용량" << inventory.GetCapacity() << std::endl;
    std::cout << "인벤토리내 아이템 수" << inventory.GetSize() << std::endl;
    inventory.PrintAllItems();
    std::cout << "------------------------\n";

    // 3. 복사 생성자 확인
    Inventory<Item> inventory2(inventory);
    std::cout << "인벤토리 총 용량" << inventory2.GetCapacity() << std::endl;
    std::cout << "인벤토리내 아이템 수" << inventory2.GetSize() << std::endl;
    inventory2.PrintAllItems();
    std::cout << "------------------------\n";

    // 4. 대입 연산자 확인
    inventory2.RemoveLastItem();  // 인벤토리2 아이템을 하나 삭제
    inventory.Assign(inventory2); // 인벤토리2를 인벤토리1에 대입
    std::cout << "------------------------\n";
    std::cout << "인벤토리 총 용량" << inventory.GetCapacity() << std::endl;
    std::cout << "인벤토리내 아이템 수" << inventory.GetSize() << std::endl;
    inventory.PrintAllItems();
    std::cout << "------------------------\n";

    // 5. 정렬 기능 확인
    std::cout << "------------------------\n";
    inventory.SortItems();
    inventory.PrintAllItems();
    std::cout << "------------------------\n";

    return 0;
}
