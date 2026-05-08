#pragma once

//#pragma warning(push)
//#pragma warning(disable :  6285 26498)
#include <spdlog/sinks/basic_file_sink.h>
#include <spdlog/sinks/wincolor_sink.h>
#include <spdlog/spdlog.h>
//#pragma warning(pop)

enum class LogLevel : int
{
    trace = SPDLOG_LEVEL_TRACE,
    debug = SPDLOG_LEVEL_DEBUG,
    info = SPDLOG_LEVEL_INFO,
    warn = SPDLOG_LEVEL_WARN,
    err = SPDLOG_LEVEL_ERROR,
    critical = SPDLOG_LEVEL_CRITICAL,
    off = SPDLOG_LEVEL_OFF,
};
/**
 * @class LogManager
 * @brief Manages logging functionality using spdlog.
 */
class LogManager
{
    friend class Engine;
public:
    /**
	 * @brief Shuts down the logging system.
	 */
    void Shutdown();
    /**
	 * @brief Changes the logging level.
	 * @param lvl The new logging level.
	 */
    void changeLvlLog(LogLevel lvl);
    /**
	 * @brief Shows the last log entries.
	 */
    void ShowLastLogs();
    /**
	 * @brief Initializes the logging system.
	 * @return True if successful, false otherwise.
	 */
    bool Init();


private:
    /**
	 * @brief Destructor for LogManager.
	 */
    ~LogManager();
    /**
	 * @brief Constructor for LogManager.
	 */
    LogManager();
  
    std::shared_ptr<spdlog::sinks::wincolor_stdout_sink<spdlog::details::console_mutex>> console; ///< Console sink for standard output.
    std::shared_ptr < spdlog::sinks::basic_file_sink_mt > file_sink; ///< File sink for logging to a file.
    std::shared_ptr<spdlog::logger> logger; ///< Logger instance.
    bool initialized; ///< Flag indicating whether the logging system is initialized.

};
