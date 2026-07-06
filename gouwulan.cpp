// ============================================================
// 购物篮系统 (Shopping Cart System)
// 编译: g++ -o ShoppingCart.exe ShoppingCart.cpp
// 运行: ./ShoppingCart.exe
// 功能: 添加商品、移除商品、查看商品、结算、磁盘存储
// ============================================================
#include <windows.h>
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <limits>

using namespace std;

// ============================================================
// 商品类 (Item)
// ============================================================
class Item {
private:
    int id;             // 商品编号
    string name;        // 商品名称
    double price;       // 商品单价
    int quantity;       // 购买数量

public:
    Item() : id(0), name(""), price(0.0), quantity(0) {}

    Item(int id, const string& name, double price, int quantity = 1)
        : id(id), name(name), price(price), quantity(quantity) {}

    // Getter
    int getId() const { return id; }
    string getName() const { return name; }
    double getPrice() const { return price; }
    int getQuantity() const { return quantity; }

    // Setter
    void setId(int i) { id = i; }
    void setName(const string& n) { name = n; }
    void setPrice(double p) { price = p; }
    void setQuantity(int q) { quantity = q; }

    // 小计
    double getSubtotal() const { return price * quantity; }

    // 序列化: id|name|price|quantity
    string serialize() const {
        ostringstream oss;
        oss << id << "|" << name << "|" << fixed << setprecision(2) << price << "|" << quantity;
        return oss.str();
    }

    // 反序列化
    static Item deserialize(const string& data) {
        Item item;
        istringstream iss(data);
        string token;
        if (getline(iss, token, '|')) item.id = stoi(token);
        if (getline(iss, token, '|')) item.name = token;
        if (getline(iss, token, '|')) item.price = stod(token);
        if (getline(iss, token, '|')) item.quantity = stoi(token);
        return item;
    }

    void display() const {
        cout << "  " << setw(4) << id << "  "
             << setw(20) << left << name << "  "
             << "¥" << setw(8) << fixed << setprecision(2) << price << "  "
             << setw(4) << quantity << "  "
             << "¥" << setw(8) << fixed << setprecision(2) << getSubtotal() << "\n";
    }
};

// ============================================================
// 购物篮类 (ShoppingCart)
// ============================================================
class ShoppingCart {
private:
    vector<Item> items;
    const string dataFile = "cart_data.txt";

public:
    ShoppingCart() { loadFromFile(); }

    // --- 添加商品 ---
    void addItem() {
        int id, qty;
        string name;
        double price;

        cout << "\n--- 添加商品 ---\n";
        cout << "请输入商品ID: ";
        cin >> id;

        // 检查是否已存在相同ID的商品
        auto it = find_if(items.begin(), items.end(),
                          [id](const Item& item) { return item.getId() == id; });

        if (it != items.end()) {
            cout << "该商品已在购物篮中，当前数量: " << it->getQuantity() << "\n";
            cout << "请输入增加的数量: ";
            cin >> qty;
            it->setQuantity(it->getQuantity() + qty);
            cout << "数量已更新!\n";
            saveToFile();
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "请输入商品名称: ";
        getline(cin, name);
        cout << "请输入商品价格: ";
        cin >> price;
        cout << "请输入购买数量: ";
        cin >> qty;

        items.push_back(Item(id, name, price, qty));
        cout << "商品添加成功!\n";
        saveToFile();
    }

    // --- 移除商品 ---
    void removeItem() {
        if (items.empty()) {
            cout << "购物篮为空!\n";
            return;
        }

        int id;
        cout << "\n--- 移除商品 ---\n";
        cout << "请输入要移除的商品ID: ";
        cin >> id;

        auto it = find_if(items.begin(), items.end(),
                          [id](const Item& item) { return item.getId() == id; });

        if (it == items.end()) {
            cout << "未找到ID为 " << id << " 的商品!\n";
            return;
        }

        cout << "找到商品: " << it->getName() << ", 当前数量: " << it->getQuantity() << "\n";
        cout << "1. 移除全部\n";
        cout << "2. 移除部分数量\n";
        cout << "请选择操作: ";
        int choice;
        cin >> choice;

        if (choice == 1) {
            items.erase(it);
            cout << "商品已全部移除!\n";
        } else if (choice == 2) {
            int removeQty;
            cout << "请输入要移除的数量: ";
            cin >> removeQty;
            if (removeQty >= it->getQuantity()) {
                items.erase(it);
                cout << "商品已全部移除!\n";
            } else {
                it->setQuantity(it->getQuantity() - removeQty);
                cout << "已移除 " << removeQty << " 件，剩余 " << it->getQuantity() << " 件\n";
            }
        }
        saveToFile();
    }

    // --- 查看指定商品 ---
    void viewItem() const {
        if (items.empty()) {
            cout << "购物篮为空!\n";
            return;
        }

        int id;
        cout << "\n--- 查看指定商品 ---\n";
        cout << "请输入商品ID: ";
        cin >> id;

        auto it = find_if(items.begin(), items.end(),
                          [id](const Item& item) { return item.getId() == id; });

        if (it == items.end()) {
            cout << "未找到ID为 " << id << " 的商品!\n";
            return;
        }

        cout << "\n商品详情:\n";
        cout << "┌─────────────────────────────────────────────┐\n";
        cout << "│ 商品ID: " << it->getId() << "\n";
        cout << "│ 商品名: " << it->getName() << "\n";
        cout << "│ 单价:   ¥" << fixed << setprecision(2) << it->getPrice() << "\n";
        cout << "│ 数量:   " << it->getQuantity() << "\n";
        cout << "│ 小计:   ¥" << fixed << setprecision(2) << it->getSubtotal() << "\n";
        cout << "└─────────────────────────────────────────────┘\n";
    }

    // --- 查看所有商品 ---
    void viewAll() const {
        if (items.empty()) {
            cout << "\n购物篮为空!\n";
            return;
        }

        cout << "\n--- 购物篮所有商品 ---\n";
        cout << "┌──────┬──────────────────────┬──────────┬──────┬──────────┐\n";
        cout << "│ ID   │ 商品名称             │ 单价     │ 数量 │ 小计     │\n";
        cout << "├──────┼──────────────────────┼──────────┼──────┼──────────┤\n";
        for (const auto& item : items) {
            item.display();
        }
        cout << "└──────┴──────────────────────┴──────────┴──────┴──────────┘\n";

        // 显示总计
        double total = 0;
        for (const auto& item : items) {
            total += item.getSubtotal();
        }
        cout << "\n商品总数: " << items.size() << " 种\n";
        cout << "总计金额: ¥" << fixed << setprecision(2) << total << "\n";
    }

    // --- 结算 ---
    void checkout() {
        if (items.empty()) {
            cout << "\n购物篮为空，无需结算!\n";
            return;
        }

        cout << "\n============= 购物结算单 =============\n";
        cout << "┌──────┬──────────────────────┬──────────┬──────┬──────────┐\n";
        cout << "│ ID   │ 商品名称             │ 单价     │ 数量 │ 小计     │\n";
        cout << "├──────┼──────────────────────┼──────────┼──────┼──────────┤\n";
        double total = 0;
        for (const auto& item : items) {
            item.display();
            total += item.getSubtotal();
        }
        cout << "└──────┴──────────────────────┴──────────┴──────┴──────────┘\n";
        cout << "\n";
        cout << "          商品种类: " << items.size() << "\n";
        cout << "          应付总计: ¥" << fixed << setprecision(2) << total << "\n";
        cout << "========================================\n";

        cout << "\n是否确认结算并清空购物篮? (y/n): ";
        char confirm;
        cin >> confirm;
        if (confirm == 'y' || confirm == 'Y') {
            // 生成结算记录
            saveReceipt(total);
            items.clear();
            saveToFile();
            cout << "结算成功! 购物篮已清空。\n";
        } else {
            cout << "已取消结算。\n";
        }
    }

    // --- 保存到文件 (序列化) ---
    void saveToFile() const {
        ofstream outFile(dataFile);
        if (!outFile) {
            cerr << "警告: 无法打开文件 " << dataFile << " 进行写入!\n";
            return;
        }
        for (const auto& item : items) {
            outFile << item.serialize() << "\n";
        }
        outFile.close();
    }

    // --- 从文件加载 (反序列化) ---
    void loadFromFile() {
        items.clear();
        ifstream inFile(dataFile);
        if (!inFile) {
            return;  // 文件不存在不是错误
        }
        string line;
        while (getline(inFile, line)) {
            if (!line.empty()) {
                items.push_back(Item::deserialize(line));
            }
        }
        inFile.close();
    }

private:
    // 保存结算小票
    void saveReceipt(double total) {
        ofstream receipt("receipt_" + getCurrentTimeStr() + ".txt");
        if (!receipt) return;

        receipt << "============= 购物结算单 =============\n";
        receipt << "时间: " << getCurrentTimeStr() << "\n";
        receipt << "--------------------------------------\n";
        for (const auto& item : items) {
            receipt << item.getName() << " x" << item.getQuantity()
                    << " = ¥" << fixed << setprecision(2) << item.getSubtotal() << "\n";
        }
        receipt << "--------------------------------------\n";
        receipt << "总计: ¥" << fixed << setprecision(2) << total << "\n";
        receipt << "======================================\n";
        receipt.close();
        cout << "小票已保存: receipt_" << getCurrentTimeStr() << ".txt\n";
    }

    string getCurrentTimeStr() const {
        time_t now = time(nullptr);
        char buf[80];
        struct tm tstruct;
        localtime_s(&tstruct, &now);
        strftime(buf, sizeof(buf), "%Y%m%d_%H%M%S", &tstruct);
        return string(buf);
    }
};

// ============================================================
// 主函数 - 控制台菜单界面
// ============================================================
int main() {
    ShoppingCart cart;
    int choice;

    cout << "\n";
    cout << "====================================\n";
    cout << "      欢迎使用购物篮系统\n";
    cout << "====================================\n";

    while (true) {
        cout << "\n";
        cout << "\n";
cout << "====================================\n";
cout << "            主菜单\n";
cout << "====================================\n";
cout << "1. 添加商品\n";
cout << "2. 移除商品\n";
cout << "3. 查看指定商品\n";
cout << "4. 查看所有商品\n";
cout << "5. 结算\n";
cout << "0. 退出\n";
cout << "====================================\n";
        cout << "请输入您的选择: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "输入无效，请输入数字!\n";
            continue;
        }

        switch (choice) {
            case 1: cart.addItem(); break;
            case 2: cart.removeItem(); break;
            case 3: cart.viewItem(); break;
            case 4: cart.viewAll(); break;
            case 5: cart.checkout(); break;
            case 0:
                cout << "\n感谢使用购物篮系统，再见!\n";
                return 0;
            default:
                cout << "无效选项，请重新选择!\n";
        }
    }

    return 0;
}
