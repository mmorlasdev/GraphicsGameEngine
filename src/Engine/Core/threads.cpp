#include "Core/threads.hpp"

#include "Managment/log.hpp"


JobsSystem::JobsSystem()
	{
		stopThreads = false;
		uint32_t workers_count = std::thread::hardware_concurrency();
		for (int i = 0; i != workers_count; i++)
		{

			auto worker = [this]() {
				while (true)
				{
					std::function<void()> job;
					{
						std::unique_lock<std::mutex> mutexLock{ queue_mutex_ };
						cv.wait(mutexLock, [this] {return stopThreads || !jobs_.empty(); });
						if (jobs_.empty() && stopThreads)
						{
							return;
						}
						job = jobs_.front();
						jobs_.pop();
						KM_INFO("\nnumber of jobs {}", jobs_.size())
					}
					if(job) job();
				}
			};
			workers_.push_back(std::thread{ std::move(worker) } );
		}
	}

	JobsSystem::~JobsSystem() {

		{
			std::unique_lock<std::mutex> mutexLock{ queue_mutex_ };
			stopThreads = true;
		}
		cv.notify_all();
		for (std::thread& worker: workers_)
		{
			worker.join();
		}
		

	}

