/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** APIClient
*/

#pragma once
#include <curl/curl.h>
#include <iostream>
#include <nlohmann/json.hpp>
#include <string>
#include <vector>

namespace network::azure
{
    using json = nlohmann::json;

    struct CurlSlist
    {
        curl_slist* list = nullptr;

        ~CurlSlist()
        {
            if (list)
                curl_slist_free_all(list);
        }

        void append(const std::string& str)
        {
            list = curl_slist_append(list, str.c_str());
        }
    };

    class ApiClient
    {
      private:
        CURL* curl;

        static size_t WriteCallback(void* contents, size_t size, size_t nmemb, std::string* output)
        {
            output->append(static_cast<char*>(contents), size * nmemb);
            return size * nmemb;
        }

        json performRequest(const std::string& url, const std::string& method,
                            const std::vector<std::string>& headers  = {},
                            const std::string&              postData = "")
        {
            if (!curl)
                throw std::runtime_error("CURL not initialized");

            std::string readBuffer;
            CurlSlist   chunk;
            for (const auto& h : headers)
                chunk.append(h);

            curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
            curl_easy_setopt(curl, CURLOPT_USERAGENT, "C++ SimpleApiClient/1.0");
            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
            curl_easy_setopt(curl, CURLOPT_WRITEDATA, &readBuffer);
            curl_easy_setopt(curl, CURLOPT_HTTPHEADER, chunk.list);
            curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
            curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);

            if (method == "POST")
            {
                curl_easy_setopt(curl, CURLOPT_POST, 1L);
                curl_easy_setopt(curl, CURLOPT_POSTFIELDS, postData.c_str());
            }
            else
            {
                curl_easy_setopt(curl, CURLOPT_HTTPGET, 1L);
            }

            CURLcode res = curl_easy_perform(curl);
            if (res != CURLE_OK)
                throw std::runtime_error(std::string("CURL error: ") + curl_easy_strerror(res));

            try
            {
                return json::parse(readBuffer);
            }
            catch (const nlohmann::json::parse_error& e)
            {
                throw std::runtime_error(std::string("JSON parse error: ") + e.what());
            }
        }

      public:
        ApiClient()
        {
            curl_global_init(CURL_GLOBAL_DEFAULT);
            curl = curl_easy_init();
        }

        ~ApiClient()
        {
            if (curl)
                curl_easy_cleanup(curl);
            curl_global_cleanup();
        }

        ApiClient(const ApiClient&)            = delete;
        ApiClient& operator=(const ApiClient&) = delete;

        json get(const std::string& url, const std::vector<std::string>& headers = {})
        {
            return performRequest(url, "GET", headers);
        }

        json post(const std::string& url, const std::string& data,
                  const std::vector<std::string>& headers = {})
        {
            return performRequest(url, "POST", headers, data);
        }
    };

} // namespace network::azure
