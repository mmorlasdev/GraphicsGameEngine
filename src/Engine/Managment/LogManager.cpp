#include "Managment/LogManager.hpp"
#include "Managment/log.hpp"
#include "spdlog/spdlog.h"
#include "spdlog/sinks/stdout_color_sinks.h"
#include "spdlog/sinks/basic_file_sink.h"


bool LogManager::Init() {

    console = std::make_shared<spdlog::sinks::stdout_color_sink_mt>();
    if (console.get() == nullptr)return false;

    console->set_level(spdlog::level::trace);
    console->set_pattern("%^[%Y-%m-%d %H:%M:%S-%e] %v%$");

     file_sink = std::make_shared<spdlog::sinks::basic_file_sink_mt>("logs/KM_logs.txt");

    if (file_sink.get() == nullptr) return false;

    file_sink->set_level(spdlog::level::trace);

    std::vector<spdlog::sink_ptr> sinks {console,file_sink};

    logger = std::make_shared<spdlog::logger>(KM_DEFAULT_LOGGER_NAME,  sinks.begin(), sinks.end());
    if (logger.get() == nullptr) return false;

    logger->set_level(spdlog::level::trace);
    logger->flush_on(spdlog::level::trace);
    spdlog::register_logger(logger);
    logger->enable_backtrace(32);
    return true;
}

void LogManager::Shutdown() {

    spdlog::shutdown();
}  

void LogManager::ShowLastLogs()
{
    spdlog::get(KM_DEFAULT_LOGGER_NAME)->dump_backtrace();
}

void LogManager::changeLvlLog(LogLevel lvl)
{
    spdlog::get(KM_DEFAULT_LOGGER_NAME)->set_level((spdlog::level::level_enum)lvl);
}

LogManager::~LogManager()
{
	
}

LogManager::LogManager()
{
	
}