#pragma once

#include <heap/seadDisposer.h>

namespace ksys::res {
class CompactionMgr;
}  // namespace ksys::res

namespace ksys::game {

class ResourceSystem {
    SEAD_SINGLETON_DISPOSER(ResourceSystem)
    ResourceSystem() = default;
    virtual ~ResourceSystem();

public:
    struct InitArg {
        sead::Heap* heap;
    };

    bool init(const InitArg& arg);

    void calc();
    void pauseTex1Load();
    void resumeTex1Load();

private:
    res::CompactionMgr* mCompactionMgr = nullptr;
    bool mPauseTex1Load = false;
};

class ScopedTex1LoadPauser {
public:
    ScopedTex1LoadPauser() { ResourceSystem::instance()->pauseTex1Load(); }
    ~ScopedTex1LoadPauser() { ResourceSystem::instance()->resumeTex1Load(); }
    ScopedTex1LoadPauser(const ScopedTex1LoadPauser&) = delete;
    ScopedTex1LoadPauser(ScopedTex1LoadPauser&&) = delete;
    auto operator=(const ScopedTex1LoadPauser&) = delete;
    auto operator=(ScopedTex1LoadPauser&&) = delete;
};

}  // namespace ksys::game
