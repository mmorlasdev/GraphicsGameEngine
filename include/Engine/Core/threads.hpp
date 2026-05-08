/**
 * @file JobsSystem.h
 * @brief Header file for the JobsSystem class.
 */
#pragma once
#include <queue>
#include <functional>
#include <future>
#include <stdio.h>

/**
 * @class JobsSystem
 * @brief A simple asynchronous job system using a thread pool.
 */
class JobsSystem
{

public:
	/**
	* @brief Constructor for JobsSystem.
	*/
	JobsSystem();
	/**
	* @brief Destructor for JobsSystem.
	*/
	~JobsSystem();

	/**
	* @brief Adds a task to the job system.
	* @tparam Function Type of the task function.
	* @tparam Args Types of the arguments for the task function.
	* @param task The task function to be executed.
	* @param args The arguments to be passed to the task function.
	* @return A std::future representing the result of the task.
	*/

	template<typename Function, typename ...Args>
	auto add(Function&& task, Args && ...args) -> std::future<decltype(task(args...))> {
		auto thunk = [task = std::move(task), ...args = std::move(args)]{ return task(args...); };
		std::lock_guard<std::mutex> lock{ queue_mutex_ };
		using ReturnType = decltype(task(args...));
		auto t = std::make_shared<std::packaged_task<ReturnType()>>(thunk);
		std::future<ReturnType> f = t->get_future();
		jobs_.push([t]() {(*t)(); });
		cv.notify_one();

		return f;
	}

private:
	std::vector<std::thread> workers_;			////< The worker threads in the pool.
	std::queue<std::function<void()>> jobs_;	///< The queue of tasks to be executed.
	std::mutex queue_mutex_;					///< Mutex for protecting access to the job queue
	std::condition_variable cv;					///< Condition variable for notifying worker threads.
	bool stopThreads;							///< Flag to signal threads to stop processing.
};
