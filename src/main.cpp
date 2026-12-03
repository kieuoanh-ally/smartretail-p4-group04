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
// [SHARED] Keyboard input (getline). Returns false on EOF.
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

int main()
{
    
  showMenu( "S001");
    return 0;
}
