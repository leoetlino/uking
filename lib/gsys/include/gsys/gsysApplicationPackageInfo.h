#pragma once

#include <utility/aglParameter.h>
#include <utility/aglParameterIO.h>
#include <utility/aglParameterObj.h>

#include <container/seadBuffer.h>
#include <heap/seadHeap.h>
#include <prim/seadSafeString.h>
#include <resource/seadArchiveRes.h>

namespace gsys {

class ApplicationPackageInfo {
public:
    ApplicationPackageInfo();
    virtual ~ApplicationPackageInfo();

    void initializeFromArchive_(sead::ArchiveRes* res, sead::Heap* heap);

    static void getConfFileName_(sead::FixedSafeString<64>* filename);
    static void getPtclConfFileName_(sead::FixedSafeString<64>* filename);
    static void getInfoFileName_(sead::FixedSafeString<64>* filename);
    static void getListFileName_(sead::FixedSafeString<64>* filename);

    static void getBinaryConfFileName_(sead::FixedSafeString<64>* filename);
    static void getBinaryPtclConfFileName_(sead::FixedSafeString<64>* filename);
    static void getBinaryInfoFileName_(sead::FixedSafeString<64>* filename);
    static void getBinaryListFileName_(sead::FixedSafeString<64>* filename);

    static const void* getGmsConfFile(sead::ArchiveRes* res);
    static const void* getPtclConfFile(sead::ArchiveRes* res);
    static const void* getGapkgInfoFile(sead::ArchiveRes* res);
    static const void* getGapkgListFile(sead::ArchiveRes* res);

private:
    class ShaderFileNameInfo : public agl::utl::IParameterObj {
    public:
        ShaderFileNameInfo();

    private:
        agl::utl::Parameter<sead::FixedSafeString<64>> mShaderBinary;
        agl::utl::Parameter<sead::FixedSafeString<64>> mShaderText;
    };

    class BfresInfo : public agl::utl::IParameterObj {
    public:
        BfresInfo();

    private:
        agl::utl::Parameter<sead::FixedSafeString<64>> mFile;
    };

    class AglShaderInfo : public agl::utl::IParameterObj {
    public:
        AglShaderInfo();

    private:
        agl::utl::Parameter<sead::FixedSafeString<64>> mSharc;
        agl::utl::Parameter<sead::FixedSafeString<64>> mSharcb;
    };

    agl::utl::IParameterIO mGapkgInfo;
    agl::utl::IParameterObj mParameterObj;
    agl::utl::Parameter<sead::FixedSafeString<64>> mPackageName;
    agl::utl::Parameter<s32> mShaderNum;
    agl::utl::Parameter<s32> mBfresNum;
    agl::utl::Parameter<s32> mAglSharcNum;
    agl::utl::IParameterIO mGapkgList;
    sead::Buffer<ShaderFileNameInfo> mShaderFilesNamesInfo;
    sead::Buffer<BfresInfo> mBfresInfos;
    sead::Buffer<AglShaderInfo> mAglShadersInfo;

    static void convToBinaryFileName_(sead::FixedSafeString<64>* filename,
                                      const sead::SafeString& path);
};

}  // namespace gsys