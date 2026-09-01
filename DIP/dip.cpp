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
    RecommendationAlgorithm algo(new TrendingRecommendation());

    algo.recommend();

    return 0;
}
