#include <iostream>
#include <unordered_map>
#include <list>
#include <string>
#include <ctime>
#include <algorithm>
#include <sstream>
using namespace std;

/* ================= Base62 Encoder ================= */
string base62Encode(long long num)
{
    const string chars =
        "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

    if (num == 0)
        return string(1, chars[0]);

    string res;
    while (num > 0)
    {
        res.push_back(chars[num % 62]);
        num /= 62;
    }
    reverse(res.begin(), res.end());
    return res;
}

/* ================= LRU Cache ================= */
class LRUCache
{
    int capacity;
    list<string> dll;
    unordered_map<string, list<string>::iterator> mp;

public:
    LRUCache(int cap) : capacity(cap) {}

    void put(const string &key)
    {
        if (mp.count(key))
        {
            dll.erase(mp[key]);
        }
        else if ((int)dll.size() == capacity)
        {
            mp.erase(dll.back());
            dll.pop_back();
        }
        dll.push_front(key);
        mp[key] = dll.begin();
    }

    void remove(const string &key)
    {
        if (mp.count(key))
        {
            dll.erase(mp[key]);
            mp.erase(key);
        }
    }
};

/* ================= URL NORMALIZER ================= */
string normalizeURL(const string &url)
{
    string res = url;

    // convert to lowercase
    transform(res.begin(), res.end(), res.begin(), ::tolower);

    // remove leading/trailing spaces
    res.erase(res.begin(), find_if(res.begin(), res.end(), [](int ch)
                                   { return !isspace(ch); }));
    res.erase(find_if(res.rbegin(), res.rend(), [](int ch)
                      { return !isspace(ch); })
                  .base(),
              res.end());

    // remove trailing slashes
    while (!res.empty() && res.back() == '/')
        res.pop_back();

    return res;
}

/* ================= URL Shortener ================= */
class URLShortener
{
    unordered_map<string, pair<string, time_t>> db; // shortURL -> {longURL, expiry}
    unordered_map<string, string> longToShort;      // normalized longURL -> shortURL
    long long counter;
    LRUCache cache;

public:
    URLShortener() : counter(0), cache(1000) {}

    string encode(const string &longURL, int ttlSeconds = 3600)
    {
        string normalized = normalizeURL(longURL);

        // check if already exists
        if (longToShort.count(normalized))
            return longToShort[normalized];

        string key = base62Encode(counter++);
        time_t expiry = time(nullptr) + ttlSeconds;

        db[key] = {longURL, expiry};
        longToShort[normalized] = "http://short.ly/" + key;
        cache.put(key);

        return longToShort[normalized];
    }

    string decode(const string &shortURL)
    {
        string key = shortURL.substr(shortURL.find_last_of('/') + 1);

        if (!db.count(key))
            return "Not Found";

        if (time(nullptr) > db[key].second)
        {
            db.erase(key);
            cache.remove(key);
            return "Expired";
        }

        cache.put(key);
        return db[key].first;
    }
};

/* ================= MAIN ================= */
int main()
{
    URLShortener service;

    cout << "=== FAANG-level URL Shortener with Normalization ===\n";
    cout << "Enter long URL: ";

    string longURL;
    getline(cin, longURL);

    string shortURL = service.encode(longURL);
    cout << "Short URL: " << shortURL << endl;

    cout << "Decoded URL: " << service.decode(shortURL) << endl;

    // test normalization
    string sortedURL = longURL;
    sort(sortedURL.begin(), sortedURL.end());     // just to test
    string shortURL2 = service.encode(sortedURL); // will normalize internally
    cout << "Short URL for sorted/modified URL: " << shortURL2 << endl;

    return 0;
}
