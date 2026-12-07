#include <iostream>
#include <vector>

class Post {
	struct Package {
		std::string sender{};
		std::string addressee{};
		double weight = 0;
	};

public:
	Post() {}

	void SetPostCapacity(size_t capacity) {
    if (capacity < packages_.size()) {
        packages_.resize(capacity);
    }

    if (capacity < packages_.capacity()) {
        packages_.shrink_to_fit();
    }

    packages_.reserve(capacity);
}

	void AddPackage(const std::string& sender, const std::string& addressee, double weight) {
		if (packages_.size() >= packages_.capacity()) {
			return;
		}
		packages_.push_back(Package{ sender,addressee,weight });
	}

	int GetFreePlace() const {
		return packages_.capacity() - packages_.size();
	}

	int GetPackagesCount() const {
		return packages_.size();
	}

	const auto& GetUnderlying() const {
		return packages_;
	}

private:
	std::vector<Package> packages_;
};