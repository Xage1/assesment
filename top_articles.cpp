#include <iostream.h>
#include <vector.h>
#include <string.h>
#include <algorithm.h>
#include <curl/curl.h>
#include "json.hpp"

using namespace std;
using json = nlohmann::json;

struct Article {
    string name;
    int comments;
};

static size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    ((string*)userp)->append((char*)contents, size * nmemb);
    return size * nmemb;
}

vector<string> topArticles(int limit) {
    vector<Article> articles;
    CURL* curl = curl_easy_init();
    if (!curl) return {};

    string buffer;
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &buffer);

    // First request to get total_pages
    curl_easy_setopt(curl, CURLOPT_URL, "https://jsonmock.hackerrank.com/api/articles?page=1");
    curl_easy_perform(curl);
    json first = json::parse(buffer);
    int total_pages = first["total_pages"];

    for (int page = 1; page <= total_pages; page++) {
        buffer.clear();
        string url = "https://jsonmock.hackerrank.com/api/articles?page=" + to_string(page);
        curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
        curl_easy_perform(curl);
        json data = json::parse(buffer);

        for (auto& item : data["data"]) {
            string name;
            if (!item["title"].is_null()) {
                name = item["title"];
            } else if (!item["story_title"].is_null()) {
                name = item["story_title"];
            } else {
                continue;
            }
            int comments = item["num_comments"].is_null() ? 0 : item["num_comments"];
            articles.push_back({name, comments});
        }
    }

    curl_easy_cleanup(curl);

    sort(articles.begin(), articles.end(), [](const Article& a, const Article& b) {
        if (a.comments != b.comments) return a.comments > b.comments;
        return a.name > b.name;
    });

    vector<string> result;
    for (int i = 0; i < limit && i < (int)articles.size(); i++) {
        result.push_back(articles[i].name);
    }
    return result;
}

int main() {
    int limit;
    cin >> limit;
    vector<string> res = topArticles(limit);
    for (string& s : res) {
        cout << s << endl;
    }
    return 0;
}
