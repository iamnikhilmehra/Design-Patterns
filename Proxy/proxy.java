/*
Proxy (Structural)

A stand-in object with the same interface as the real one. It controls
access to the real object and can add work before/after forwarding the call.

Common types:
- Virtual proxy:    create the expensive real object only when first needed (lazy loading)
- Protection proxy: check permissions before forwarding
- Caching proxy:    return a saved result instead of calling the real object again
- Remote proxy:     local object that hides a network call (gRPC/RMI stubs)
Real Java example: Spring @Transactional beans and Hibernate lazy entities are proxies.

This example combines virtual + protection + caching for a video service.

Proxy vs Decorator: same structure. Decorator ADDS features and the client builds the chain.
Proxy CONTROLS ACCESS and usually manages the real object's lifecycle itself.
*/

import java.util.*;

interface VideoService {
    String getVideo(String userRole, String videoId);
}

// Real subject: expensive to create, slow to call
class RealVideoService implements VideoService {
    public RealVideoService() {
        System.out.println("RealVideoService: connecting to storage (expensive)...");
    }

    @Override
    public String getVideo(String userRole, String videoId) {
        System.out.println("RealVideoService: downloading " + videoId + " from storage");
        return "<bytes of " + videoId + ">";
    }
}

class VideoServiceProxy implements VideoService {
    private RealVideoService realService;   // created lazily
    private final Map<String, String> cache = new HashMap<>();

    @Override
    public String getVideo(String userRole, String videoId) {
        // protection
        if (videoId.startsWith("premium_") && !userRole.equals("PREMIUM")) {
            return "Access denied: " + videoId + " needs a premium plan";
        }

        // caching
        if (cache.containsKey(videoId)) {
            System.out.println("Proxy: cache hit for " + videoId);
            return cache.get(videoId);
        }

        // virtual (lazy creation)
        if (realService == null) {
            realService = new RealVideoService();
        }

        String video = realService.getVideo(userRole, videoId);
        cache.put(videoId, video);
        return video;
    }
}

class Main {
    public static void main(String[] args) {
        VideoService proxy = new VideoServiceProxy();  // nothing expensive happens yet

        System.out.println(proxy.getVideo("FREE", "premium_movie"));    // denied, real service never created
        System.out.println(proxy.getVideo("FREE", "trailer"));          // creates real service + downloads
        System.out.println(proxy.getVideo("PREMIUM", "trailer"));       // cache hit
        System.out.println(proxy.getVideo("PREMIUM", "premium_movie")); // allowed, downloads
    }
}
