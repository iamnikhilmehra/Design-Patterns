#include <iostream>
using namespace std;

class RecommendationStrategy {
public:
    virtual void recommend() = 0;
    virtual ~RecommendationStrategy() = default;
};

class TrendingRecommendation : public RecommendationStrategy {
public:
    void recommend() override {
        cout << "Trending Recommendation\n";
    }
};

class RecentRecommendation : public RecommendationStrategy {
public:
    void recommend() override {
        cout << "Recent Recommendation\n";
    }
};

class RecommendationAlgorithm {
private:
    RecommendationStrategy* recommendationStrategy;

public:
    RecommendationAlgorithm(RecommendationStrategy* recommendationStrategy) {
        this->recommendationStrategy = recommendationStrategy;
    }

    void recommend() {
        recommendationStrategy->recommend();
    }
};

int main() {
    // stack objects: no `new`, so nothing to delete (the old version leaked the strategy)
    TrendingRecommendation trending;
    RecommendationAlgorithm algo(&trending);
    algo.recommend();

    RecentRecommendation recent;
    RecommendationAlgorithm algo2(&recent);
    algo2.recommend();

    return 0;
}
