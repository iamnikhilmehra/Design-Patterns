/*
Proxy (Structural)

A stand-in object with the same interface as the real one. It controls
access to the real object and can add work before/after forwarding the call.

Common types:
- Virtual proxy:    create the expensive real object only when first needed (lazy loading)
- Protection proxy: check permissions before forwarding
- Caching proxy:    return a saved result instead of calling the real object again
- Remote proxy:     local object that hides a network call (gRPC/RMI stubs)

This example combines virtual + protection + caching for a video service.

Proxy vs Decorator: same structure. Decorator ADDS features and the client builds the chain.
Proxy CONTROLS ACCESS and usually manages the real object's lifecycle itself.
*/

#include <iostream>
#include <string>
#include <unordered_map>
using namespace std;

class VideoService {
public:
    virtual string getVideo(string userRole, string videoId) = 0;
    virtual ~VideoService() = default;
};

// Real subject: expensive to create, slow to call
class RealVideoService : public VideoService {
public:
    RealVideoService() {
        cout << "RealVideoService: connecting to storage (expensive)..." << endl;
    }

    string getVideo(string userRole, string videoId) override {
        cout << "RealVideoService: downloading " << videoId << " from storage" << endl;
        return "<bytes of " + videoId + ">";
    }
};

class VideoServiceProxy : public VideoService {
private:
    RealVideoService* realService = nullptr;   // created lazily
    unordered_map<string, string> cache;

public:
    VideoServiceProxy() = default;

    // owns raw pointers: copying would delete them twice, so disable copies
    VideoServiceProxy(const VideoServiceProxy&) = delete;
    VideoServiceProxy& operator=(const VideoServiceProxy&) = delete;

    string getVideo(string userRole, string videoId) override {
        // protection
        if (videoId.rfind("premium_", 0) == 0 && userRole != "PREMIUM") {
            return "Access denied: " + videoId + " needs a premium plan";
        }

        // caching
        if (cache.count(videoId)) {
            cout << "Proxy: cache hit for " << videoId << endl;
            return cache[videoId];
        }

        // virtual (lazy creation)
        if (realService == nullptr) {
            realService = new RealVideoService();
        }

        string video = realService->getVideo(userRole, videoId);
        cache[videoId] = video;
        return video;
    }

    ~VideoServiceProxy() override {
        delete realService;
    }
};

int main() {
    VideoServiceProxy proxy;  // nothing expensive happens yet

    cout << proxy.getVideo("FREE", "premium_movie") << endl;   // denied, real service never created
    cout << proxy.getVideo("FREE", "trailer") << endl;         // creates real service + downloads
    cout << proxy.getVideo("PREMIUM", "trailer") << endl;      // cache hit
    cout << proxy.getVideo("PREMIUM", "premium_movie") << endl;// allowed, downloads

    return 0;
}
