// download.hpp
#pragma once

#include <fstream>
#include <iostream>
#include <string>
#include <sys/types.h>

#include <curl/curl.h>

#include <a1/core/version.hpp>

namespace a1pm::curl {
	inline size_t
	write_callback(void *contents, size_t size, size_t nmemb, void *userp)
	{
		std::ofstream *outFile = static_cast<std::ofstream *>(userp);
		size_t totalSize = size * nmemb;
		outFile->write(static_cast<char *>(contents), totalSize);
		return totalSize;
	}

	inline int progress_callback(void *clientp,
	                             double dltotal,
	                             double dlnow,
	                             double ultotal,
	                             double ulnow)
	{
		if (dltotal > 0) {
			int percent = static_cast<int>((dlnow / dltotal) * 100);
			xmz::print("\rdownload progress:", percent, "%");
			xmz::println("");
		}
		return 0;
	}

	inline bool download_file(const std::string &url,
	                          const std::string &output_path,
	                          std::string &error_msg)
	{
		CURL *curl = curl_easy_init();
		if (!curl) {
			error_msg = "curl_easy_init() failed";
			return false;
		}

		std::ofstream outFile(output_path, std::ios::binary);
		if (!outFile.is_open()) {
			error_msg = "unable to open the output file: " + output_path;
			curl_easy_cleanup(curl);
			return false;
		}

		curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
		curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
		curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
		curl_easy_setopt(curl, CURLOPT_WRITEDATA, &outFile);
		curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 0L);
		curl_easy_setopt(curl, CURLOPT_PROGRESSFUNCTION, progress_callback);
		curl_easy_setopt(curl, CURLOPT_CONNECTTIMEOUT, 10L);
		curl_easy_setopt(curl, CURLOPT_TIMEOUT, 300L);
		curl_easy_setopt(curl, CURLOPT_LOW_SPEED_LIMIT, 1024L);
		curl_easy_setopt(curl, CURLOPT_LOW_SPEED_TIME, 30L);
		curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
		curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
		curl_easy_setopt(curl,
		                 CURLOPT_USERAGENT,
		                 ("a1pm/" + std::string(a1::version::a1pm)).c_str());
		CURLcode res = curl_easy_perform(curl);
		long httpCode = 0;
		curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &httpCode);
		curl_easy_cleanup(curl);
		outFile.close();

		if (res != CURLE_OK) {
			error_msg = "curl_easy_perform() failed: " +
			            std::string(curl_easy_strerror(res));
			return false;
		}

		if (httpCode >= 400) {
			error_msg = "HTTP error code: " + std::to_string(httpCode);
			return false;
		}
		xmz::println("");
		return true;
	}
} // namespace a1pm::curl
