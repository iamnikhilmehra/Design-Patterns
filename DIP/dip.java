interface RecommendationStrategy {
    void recommend();
}

class TrendingRecommendation implements RecommendationStrategy {

    @Override
    public void recommend() {
        System.out.println("Trending Recommendation");
    }
}

class RecentRecommendation implements RecommendationStrategy {

    @Override
    public void recommend() {
        System.out.println("Recent Recommendation");
    }
}

class RecommendationAlgorithm {

    private RecommendationStrategy recommendationStrategy;

    public RecommendationAlgorithm(RecommendationStrategy recommendationStrategy) {
        this.recommendationStrategy = recommendationStrategy;
    }

    public void recommend() {
        recommendationStrategy.recommend();
    }
}

class Main {

    public static void main(String[] args) {

        RecommendationAlgorithm recommendationAlgorithm =
            new RecommendationAlgorithm(new TrendingRecommendation());

        recommendationAlgorithm.recommend();

        new RecommendationAlgorithm(new RecentRecommendation()).recommend();
    }
}
