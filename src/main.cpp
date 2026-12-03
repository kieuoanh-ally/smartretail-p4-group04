#include <iostream>
#include <cctype>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

struct Product 
{
    string id, name, category, brand;
    long long price = 0;
    double rating  = 0.0;
};

struct Inventory 
{
    string storeId, productId;
    int stock = 0;
};

struct Promotion 
{
    string promoId, productId;
    int percent = 0;
    int minQuantity = 0;
};

struct Feedback 
{
    string feedbackId, timestamp, storeId, productId;
    int npsScore = 0;
    string comment;
};

struct CartLine 
{
    int productIndex = -1;
    string productId, name;
    int quantity = 0;
    int promoIndex = -1; 
    long long linePrice = 0;
};

struct topicRule 
{
    string topic;
    vector<string> keywords;
};

// Function prototypes
void printProductDetails(const vector<Product>& products,
                         const vector<Inventory>& inventory,
                         const vector<Promotion>& promotions,
                         const string& storeId, int index);

int askProductIndex(const vector<Product>& products, bool& eof);

string tolower(const string& str)
{
    string result = str;
    for (char& c : result)
    {
        c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    }
    return result;
}

string toUpper(const string& str)
{
    string result = str;
    for (char& c : result)
    {
        c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
    }
    return result;
}

// =============================================================================
//  Show menu
// =============================================================================
void showMenu(const string& storeId)
{
    cout << "\nRETAIL STAFF ASSISTANT - " << storeId << "\n"
         << "--------------------------------\n"
         << "1. Search Product\n"
         << "2. Check Inventory\n"
         << "3. Check Promotion\n"
         << "4. Checkout Calculator\n"
         << "5. Feedback Summary (extension)\n"
         << "6. Recommend Product (extension)\n"
         << "0. Exit\n"
         << "> " << flush;
}

// =============================================================================
// findBestPromotion: find the best promotion for a product given its productId and quantity
// =============================================================================
int findBestPromotion(const vector<Promotion>& promotions, const string& productId, int quantity)
{
    int bestIdx = -1;
    string prodLower = tolower(productId);

    for (size_t i = 0; i < promotions.size(); ++i)
    {
        if (tolower(promotions[i].productId) == prodLower && quantity >= promotions[i].minQuantity)
        {
            if (bestIdx == -1 || promotions[i].percent > promotions[static_cast<size_t>(bestIdx)].percent)
            {
                bestIdx = static_cast<int>(i);
            }
        }
    }
    return bestIdx;
}

// =============================================================================
// calculateFinalPrice: calculate the final price for a product given its price, quantity, and promotion percent
// =============================================================================
long long calculateFinalPrice(long long price, int quantity, int percent)
{
    if (quantity <= 0 || price <= 0) return 0;
    if (percent < 0) percent = 0;
    if (percent > 100) percent = 100;
    return price * quantity * (100 - percent) / 100;
}


// =============================================================================
// quantityInCart: calculate the total quantity of a product in the cart
// =============================================================================
int quantityInCart(const vector<CartLine>& cart, const string& productId)
{
    int total = 0;
    for (size_t i = 0; i < cart.size(); i++)
    {
        if (cart[i].productId == productId) total += cart[i].quantity;
    }
    return total;
}

string trim(const string& str)
{
    size_t first = str.find_first_not_of(" \t\n\r");
    if (first == string::npos)
    {
        return "";
    }
    size_t last = str.find_last_not_of(" \t\n\r");
    return str.substr(first, last - first + 1);
}

string padRight(const string& s, int width)
{
    string result = s;
    while (static_cast<int>(result.size()) < width) result += ' ';
    return result;
}

string padLeft(const string& s, int width)
{
    string result = s;
    while (static_cast<int>(result.size()) < width) result = " " + result;
    return result;
}
// Split a CSV line into trimmed fields, handling quotes. Keeps an empty last field.
vector<string> splitCSV(const string& line)
{
    vector<string> result;
    string current;
    bool inQuotes = false;

    for (char c : line)
    {
        if (c == '"')
        {
            inQuotes = !inQuotes;
        }
        else if (c == ',' && !inQuotes)
        {
            result.push_back(trim(current));
            current.clear();
        }
        else
        {
            current += c;
        }
    }
    result.push_back(trim(current));
    return result;
}

bool toInt(string text, int& value)
{
    text = trim(text);
    if (text.empty()) return false;

    long long temp = 0;
    int n = static_cast<int>(text.size());
    for (int i = 0; i < n; i++)
    {
        if (text[i] < '0' || text[i] > '9') return false;
        temp = temp * 10 + (text[i] - '0');
        if (temp > 1000000000LL) return false;
    }
    value = static_cast<int>(temp);
    return true;
}

bool toLongLong(const string& text, long long& value)
{
    string trimmed = trim(text);
    if (trimmed.empty()) return false;

    long long temp = 0;
    for (char c : trimmed)
    {
        if (c < '0' || c > '9') return false;
        temp = temp * 10 + (c - '0');
        if (temp > 1000000000000000000LL) return false;   // arbitrary limit, avoids overflow
    }
    value = temp;
    return true;
}

bool toDouble(const string& text, double& value)
{
    string s = trim(text);
    int n = static_cast<int>(s.size());
    int i = 0;
    long long whole = 0;
    int digitsBefore = 0;
    while (i < n && s[i] >= '0' && s[i] <= '9')
    {
        whole = whole * 10 + (s[i] - '0');
        i++;
        digitsBefore++;
        if (digitsBefore > 6) return false;
    }
    if (digitsBefore == 0) return false;
    double result = static_cast<double>(whole);
    if (i < n)
    {
        if (s[i] != '.') return false;
        i++;
        int digitsAfter = 0;
        double scale = 0.1;
        while (i < n && s[i] >= '0' && s[i] <= '9')
        {
            result += (s[i] - '0') * scale;
            scale /= 10.0;
            i++;
            digitsAfter++;
        }
        if (digitsAfter == 0 || i < n) return false;
    }
    value = result;
    return true;
}

// Format money with commas 
string formatMoney(long long amount)
{
    bool negative = amount < 0;
    string result = to_string(negative ? -amount : amount);
    int n = static_cast<int>(result.size());
    for (int i = n - 3; i > 0; i -= 3)
    {
        result.insert(i, ",");
    }
    if (negative)
    {
        result = "-" + result;
    }
    return result;
}

string ratingText(double rating)
{
    int tenths = static_cast<int>(rating * 10.0 + 0.5);
    return to_string(tenths / 10) + "." + to_string(tenths % 10);
}

string averageText(int sum, int count)
{
    int tenths = (sum * 20 + count) / (2 * count);   // = round(sum * 10 / count)
    return to_string(tenths / 10) + "." + to_string(tenths % 10);
}

bool isWordChar(char c)
{
    return (c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

// Substring match (case-insensitive).
bool containsKeyword(const string& text, const vector<string>& keywords)
{
    string lowerText = tolower(text);
    for (const string& keyword : keywords)
    {
        if (lowerText.find(tolower(keyword)) != string::npos)
        {
            return true;
        }
    }
    return false;
}

bool containsWholeWord(const string& text, const string& keyword)
{
    size_t pos = text.find(keyword);
    while (pos != string::npos)
    {
        bool startOk = (pos == 0) || !isWordChar(text[pos - 1]);
        size_t endPos = pos + keyword.size();
        bool endOk = (endPos >= text.size()) || !isWordChar(text[endPos]);
        if (startOk && endOk) return true;
        pos = text.find(keyword, pos + 1);
    }
    return false;
}

// =============================================================================
// Keyboard input (getline). Returns false on EOF.
// =============================================================================
bool readLine(string& line)
{
    if (!getline(cin, line)) return false;
    if (!line.empty() && line[line.size() - 1] == '\r') line.erase(line.size() - 1);   // CRLF input.txt
    return true;
}

bool readPrompt(const string& prompt, string& answer)
{
    cout << prompt << flush;
    return readLine(answer);
}

bool confirmAction(const string& question, bool& yes)
{
    yes = false;
    cout << question << " (y/n): " << flush;
    string response;
    if (!readLine(response)) return false;
    response = trim(response);
    yes = !response.empty() && (response[0] == 'y' || response[0] == 'Y');
    return true;
}

// =============================================================================
// Product lookup: sort + binary search (case-insensitive)
// =============================================================================
// Sort products by id (bubble sort). MUST run after loading, findProduct relies on it.
void sortProducts(vector<Product>& products)
{
    int n = static_cast<int>(products.size());
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - 1 - i; j++)
        {
            if (tolower(products[j].id) > tolower(products[j + 1].id))
            {
                Product temp = products[j];
                products[j] = products[j + 1];
                products[j + 1] = temp;
            }
        }
    }
}

// RECURSIVE binary search on the SORTED vector (ids compared in lower-case).
// Searches products[left..right]; returns the index or -1. (The required recursive function.)
int binarySearchProduct(const vector<Product>& products, const string& target, int left, int right)
{
    if (left > right) return -1;   // base case: empty range -> not found

    int mid = left + (right - left) / 2;
    string midId = tolower(products[mid].id);

    if (midId == target)
    {
        return mid;
    }
    if (midId < target)
    {
        return binarySearchProduct(products, target, mid + 1, right);   // go right
    }
    return binarySearchProduct(products, target, left, mid - 1);        // go left
}

// Find a product by id (case-insensitive). Returns index or -1. Needs sortProducts() first.
int findProduct(const vector<Product>& products, const string& productId)
{
    return binarySearchProduct(products, tolower(trim(productId)), 0, static_cast<int>(products.size()) - 1);
}

// Linear search (unsorted vector). Returns index or -1.
int findInventoryIndex(const vector<Inventory>& inventory, const string& storeId, const string& productId)
{
    string storeLower = tolower(storeId);
    string prodLower = tolower(productId);

    for (size_t i = 0; i < inventory.size(); ++i)
    {
        if (tolower(inventory[i].storeId) == storeLower && tolower(inventory[i].productId) == prodLower)
        {
            return static_cast<int>(i);
        }
    }
    return -1;
}

// =============================================================================
//  Stock, promotions and price (for key 1,2,3,4)
// Stock of (store, product); -1 when there is NO inventory record.
// =============================================================================
int getStock(const vector<Inventory>& inventory, const string& storeId, const string& productId)
{
    int index = findInventoryIndex(inventory, storeId, productId);
    if (index == -1) return -1;
    return inventory[index].stock;
}

string getStockStatus(int stock)
{
    if (stock < 0) return "NO RECORD";
    if (stock == 0) return "OUT OF STOCK";
    if (stock <= 2) return "CRITICAL";
    if (stock <= 5) return "LOW STOCK";
    return "AVAILABLE";
}

// =============================================================================
// skip bad lines with a warning on cerr, never stop.
// =============================================================================
void warnLine(const string& fileName, int lineNo, const string& what, const string& reason)
{
    cerr << "Warning: " << fileName << " line " << lineNo;
    if (!what.empty()) cerr << " (" << what << ")";
    cerr << ": " << reason << " - line skipped\n";
}

bool loadProducts(const string& path, vector<Product>& products)
{
    ifstream file(path);
    if (!file.is_open())
    {
        cerr << "Error: cannot open file '" << path << "' (missing or unreadable)\n";
        return false;
    }

    string line;
    if (!getline(file, line)) return true;   // empty file
    int lineNum = 1;

    while (getline(file, line))
    {
        lineNum++;
        if (trim(line).empty()) continue;

        vector<string> cols = splitCSV(line);
        if (cols.size() != 6)
        {
            warnLine("products.csv", lineNum, "", "expected 6 fields but found " + to_string(cols.size()));
            continue;
        }

        Product p;
        p.id = cols[0];
        p.name = cols[1];
        p.category = cols[2];
        p.brand = cols[3];

        if (p.id.empty() || p.name.empty())
        {
            warnLine("products.csv", lineNum, p.id, "empty product id or name");
            continue;
        }
        if (!toLongLong(cols[4], p.price) || p.price <= 0)
        {
            warnLine("products.csv", lineNum, p.id, "invalid price '" + cols[4] + "'");
            continue;
        }
        if (!toDouble(cols[5], p.rating) || p.rating > 5.0)
        {
            warnLine("products.csv", lineNum, p.id, "invalid rating '" + cols[5] + "'");
            continue;
        }

        bool duplicate = false;
        for (size_t i = 0; i < products.size(); i++)
        {
            if (tolower(products[i].id) == tolower(p.id))
            {
                duplicate = true;
                break;
            }
        }
        if (duplicate)
        {
            warnLine("products.csv", lineNum, p.id, "duplicate product id (first one kept)");
            continue;
        }

        products.push_back(p);
    }
    sortProducts(products);   // findProduct (binary search) needs this
    return true;
}

bool loadInventory(const string& path, const vector<Product>& products, vector<Inventory>& inventory)
{
    ifstream file(path);
    if (!file.is_open())
    {
        cerr << "Error: cannot open file '" << path << "' (missing or unreadable)\n";
        return false;
    }

    string line;
    if (!getline(file, line)) return true;
    int lineNum = 1;

    while (getline(file, line))
    {
        lineNum++;
        if (trim(line).empty()) continue;

        vector<string> cols = splitCSV(line);
        if (cols.size() != 3)
        {
            warnLine("inventory.csv", lineNum, "", "expected 3 fields but found " + to_string(cols.size()));
            continue;
        }

        Inventory inv;
        inv.storeId = cols[0];
        inv.productId = cols[1];
        string what = inv.storeId + "/" + inv.productId;

        if (inv.storeId.empty())
        {
            warnLine("inventory.csv", lineNum, what, "empty store id");
            continue;
        }
        if (findProduct(products, inv.productId) == -1)
        {
            warnLine("inventory.csv", lineNum, what, "product '" + inv.productId + "' not found");
            continue;
        }
        if (!toInt(cols[2], inv.stock))
        {
            warnLine("inventory.csv", lineNum, what, "invalid stock '" + cols[2] + "'");
            continue;
        }
        if (findInventoryIndex(inventory, inv.storeId, inv.productId) != -1)
        {
            warnLine("inventory.csv", lineNum, what, "duplicate stock row (first one kept)");
            continue;
        }

        inventory.push_back(inv);
    }
    return true;
}

// =============================================================================
// [KEY 1] Search Product
// =============================================================================

// Returns false only when input ended (EOF).
bool searchProduct(const vector<Product>& products, const vector<Inventory>& inventory,
                   const vector<Promotion>& promotions, const string& storeId)
{
    string input;
    if (!readPrompt("Product ID or keyword: ", input)) return false;
    input = trim(input);
    if (input.empty())
    {
        cout << "Please enter a product ID or a keyword.\n";
        return true;
    }

    // 1) exact product id (case-insensitive)
    int index = findProduct(products, input);
    if (index != -1)
    {
        printProductDetails(products, inventory, promotions, storeId, index);
        return true;
    }

    // 2) keyword inside the name (case-insensitive)
    string keyword = tolower(input);
    vector<int> matches;
    for (size_t i = 0; i < products.size(); i++)
    {
        if (tolower(products[i].name).find(keyword) != string::npos) matches.push_back(static_cast<int>(i));
    }

    if (matches.empty())
    {
        cout << "No product found for '" << input << "'.\n";
    }
    else if (matches.size() == 1)
    {
        printProductDetails(products, inventory, promotions, storeId, matches[0]);
    }
    else
    {
        cout << matches.size() << " products match '" << input << "':\n";
        for (size_t i = 0; i < matches.size(); i++)
        {
            const Product& p = products[matches[i]];
            cout << "  " << padRight(p.id, 6) << padRight(p.name, 32) << formatMoney(p.price) << " VND\n";
        }
    }
    return true;
}

void printProductDetails(const vector<Product>& products, const vector<Inventory>& inventory,
                         const vector<Promotion>& promotions, const string& storeId, int index)
{
    const Product& p = products[index];
    cout << "Product: " << padRight(p.name, 21) << " (" << p.id << ")\n";
    cout << "Category: " << p.category << " | Brand: " << p.brand << " | Rating: " << ratingText(p.rating) << "\n";
    cout << "Price: " << formatMoney(p.price) << " VND\n";

    int stock = getStock(inventory, storeId, p.id);
    if (stock < 0)
    {
        cout << "Stock: no inventory record at " << storeId << "\n";
    }
    else
    {
        cout << "Stock: " << stock << " - " << getStockStatus(stock) << "\n";
    }

    // Final price is shown for quantity 1: best promotion that applies to 1 item.
    int best = findBestPromotion(promotions, p.id, 1);
    int percent = 0;
    if (best != -1)
    {
        percent = promotions[best].percent;
        cout << "Promotion: " << promotions[best].promoId << " - " << percent << "% OFF\n";
    }
    else
    {
        bool hasAny = false;
        for (size_t i = 0; i < promotions.size(); i++)
        {
            if (tolower(promotions[i].productId) == tolower(p.id)) hasAny = true;
        }
        if (hasAny)
            cout << "Promotion: none for quantity 1 (see key 3 for quantity deals)\n";
        else
            cout << "Promotion: none\n";
    }
    cout << "Final price: " << formatMoney(calculateFinalPrice(p.price, 1, percent)) << " VND\n";
}

// =============================================================================
// [KEY 2] Check Inventory
// =============================================================================

bool checkInventory(const vector<Product>& products, const vector<Inventory>& inventory, const string& storeId)
{
    bool eof = false;
    int index = askProductIndex(products, eof);
    if (eof) return false;
    if (index == -1) return true;

    const Product& p = products[index];
    int stock = getStock(inventory, storeId, p.id);
    if (stock < 0)
    {
        cout << p.id << " " << p.name << " at " << storeId << ": no inventory record\n";
    }
    else
    {
        cout << p.id << " " << p.name << " at " << storeId << ": " << stock << " - " << getStockStatus(stock) << "\n";
    }
    return true;
}

// =============================================================================
// [KEY 3] Check Promotion
// =============================================================================

bool checkPromotion(const vector<Product>& products, const vector<Promotion>& promotions)
{
    bool eof = false;
    int index = askProductIndex(products, eof);
    if (eof) return false;
    if (index == -1) return true;

    const Product& p = products[index];
    int shown = 0;
    for (size_t i = 0; i < promotions.size(); i++)
    {
        if (tolower(promotions[i].productId) != tolower(p.id)) continue;
        if (shown == 0) cout << "Promotions for " << p.id << " " << p.name << ":\n";
        cout << "  " << promotions[i].promoId << " - " << promotions[i].percent << "% OFF from "
             << promotions[i].minQuantity << " item(s)\n";
        shown++;
    }
    if (shown == 0) cout << "No promotions for " << p.id << " " << p.name << ".\n";
    return true;
}

bool loadPromotions(const string& path, const vector<Product>& products, vector<Promotion>& promotions)
{
    ifstream file(path);
    if (!file.is_open())
    {
        cerr << "Error: cannot open file '" << path << "' (missing or unreadable)\n";
        return false;
    }

    string line;
    if (!getline(file, line)) return true;
    int lineNum = 1;

    while (getline(file, line))
    {
        lineNum++;
        if (trim(line).empty()) continue;

        vector<string> cols = splitCSV(line);
        if (cols.size() != 4)
        {
            warnLine("promotions.csv", lineNum, "", "expected 4 fields but found " + to_string(cols.size()));
            continue;
        }

        Promotion promo;
        promo.promoId = cols[0];
        promo.productId = cols[1];

        if (promo.promoId.empty())
        {
            warnLine("promotions.csv", lineNum, "", "empty promo id");
            continue;
        }
        if (findProduct(products, promo.productId) == -1)
        {
            warnLine("promotions.csv", lineNum, promo.promoId, "product '" + promo.productId + "' not found");
            continue;
        }
        // toInt rejects letters and negatives; tell the two cases apart for the warning
        if (!toInt(cols[2], promo.percent))
        {
            if (!cols[2].empty() && cols[2][0] == '-')
                warnLine("promotions.csv", lineNum, promo.promoId, "discount " + cols[2] + " is outside 0-100");
            else
                warnLine("promotions.csv", lineNum, promo.promoId, "discount '" + cols[2] + "' is not a number");
            continue;
        }
        if (promo.percent > 100)
        {
            warnLine("promotions.csv", lineNum, promo.promoId, "discount " + cols[2] + " is outside 0-100");
            continue;
        }
        if (!toInt(cols[3], promo.minQuantity) || promo.minQuantity < 1)
        {
            warnLine("promotions.csv", lineNum, promo.promoId, "invalid min_quantity '" + cols[3] + "'");
            continue;
        }

        promotions.push_back(promo);
    }
    return true;
}
// =============================================================================

int askProductIndex(const vector<Product>& products, bool& eof)
{
    string id;
    if (!readPrompt("Product ID: ", id))
    {
        eof = true;
        return -1;
    }
    id = trim(id);
    if (id.empty())
    {
        cout << "Product ID must not be empty.\n";
        return -1;
    }
    int index = findProduct(products, id);
    if (index == -1) cout << "Product '" << id << "' not found.\n";
    return index;
}

int main()
{
    
  showMenu( "S001");
  // the following code is just prototype
  string storeId = "S001";
    string folder = "data/sample/";

    vector<Product> products;
    vector<Inventory> inventory;
    vector<Promotion> promotions;

    // Load data
    if (!loadProducts(folder + "products.csv", products))
        return 1;

    if (!loadInventory(folder + "inventory.csv", products, inventory))
        return 1;

    if (!loadPromotions(folder + "promotions.csv", products, promotions))
        return 1;

    // Menu loop
    string choice;

    while (true)
    {
        showMenu(storeId);

        if (!readLine(choice))
            break;

        choice = trim(choice);

        if (choice == "0")
        {
            cout << "Goodbye!\n";
            break;
        }
        else if (choice == "1")
        {
            if (!searchProduct(products, inventory, promotions, storeId))
                break;
        }
        else if (choice == "2")
        {
            if (!checkInventory(products, inventory, storeId))
                break;
        }
        else if (choice == "3")
        {
            if (!checkPromotion(products, promotions))
                break;
        }
        else
        {
            cout << "Invalid option. Please choose 0-6.\n";
        }
    }
    // end of prototype code
    cout << "\nEnd of input. Goodbye.\n";
    return 0;
}