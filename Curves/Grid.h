#pragma once
#include <vector>
namespace Quant
{
	template <typename T>
	class Grid
	{
	public:
		explicit Grid(const std::vector<T>& gridPoints) :
			gridPoints_(gridPoints)
		{
		};
		 ~Grid()=default;

		const std::vector<T>& gridPoints() const
		{
			return gridPoints_;
		}
        std::size_t size() const
        {
            return gridPoints_.size();
        }

        bool empty() const
        {
            return gridPoints_.empty();
        }

        void add(const T& point)
        {
            gridPoints_.push_back(point);
        }

        const T& operator[](std::size_t index) const
        {
            return gridPoints_.at(index);
        }
	private:
		std::vector<T> gridPoints_;
	};

}
