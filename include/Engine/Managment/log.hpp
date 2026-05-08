#pragma once
//#pragma warning(push)
//#pragma warning(disable :  6285 26498)
#include <spdlog/spdlog.h>
//#pragma warning(pop)

#define KM_DEFAULT_LOGGER_NAME  "KM_Logger"

#ifdef DEBUG
	#define KM_TRACE(...) if(spdlog::get(KM_DEFAULT_LOGGER_NAME)!=nullptr) {spdlog::get(KM_DEFAULT_LOGGER_NAME)->trace(__VA_ARGS__);}
	#define KM_DEBUG(...) if(spdlog::get(KM_DEFAULT_LOGGER_NAME)!=nullptr) {spdlog::get(KM_DEFAULT_LOGGER_NAME)->debug(__VA_ARGS__);}
	#define KM_ERROR(...) if(spdlog::get(KM_DEFAULT_LOGGER_NAME)!=nullptr) {spdlog::get(KM_DEFAULT_LOGGER_NAME)->error(__VA_ARGS__);}
	#define KM_INFO(...) if(spdlog::get(KM_DEFAULT_LOGGER_NAME)!=nullptr) {spdlog::get(KM_DEFAULT_LOGGER_NAME)->info(__VA_ARGS__);}
	#define KM_WARNING(...) if(spdlog::get(KM_DEFAULT_LOGGER_NAME)!=nullptr) {spdlog::get(KM_DEFAULT_LOGGER_NAME)->warn(__VA_ARGS__);}
	#define KM_ASSERT(expr) \
    if (!(expr)) \
        aFailed(__FILE__, __LINE__)
#elif defined(NDEBUG) 

	#define KM_TRACE(...)
	#define KM_DEBUG(...)
	#define KM_ERROR(...) if(spdlog::get(KM_DEFAULT_LOGGER_NAME)!=nullptr) {spdlog::get(KM_DEFAULT_LOGGER_NAME)->error(__VA_ARGS__);}
	#define KM_INFO(...) if(spdlog::get(KM_DEFAULT_LOGGER_NAME)!=nullptr) {spdlog::get(KM_DEFAULT_LOGGER_NAME)->info(__VA_ARGS__);}
	#define KM_WARNING(...) if(spdlog::get(KM_DEFAULT_LOGGER_NAME)!=nullptr) {spdlog::get(KM_DEFAULT_LOGGER_NAME)->warn(__VA_ARGS__);}

#elif defined(RDBInfo) 
	#define KM_TRACE(...)
	#define KM_DEBUG(...)
	#define KM_ERROR(...) if(spdlog::get(KM_DEFAULT_LOGGER_NAME)!=nullptr) {spdlog::get(KM_DEFAULT_LOGGER_NAME)->error(__VA_ARGS__);}
	#define KM_INFO(...) if(spdlog::get(KM_DEFAULT_LOGGER_NAME)!=nullptr) {spdlog::get(KM_DEFAULT_LOGGER_NAME)->info(__VA_ARGS__);}
	#define KM_WARNING(...) if(spdlog::get(KM_DEFAULT_LOGGER_NAME)!=nullptr) {spdlog::get(KM_DEFAULT_LOGGER_NAME)->warn(__VA_ARGS__);}
#endif





