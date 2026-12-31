// What Bloodshot uses from the macOS 15 SDK, for a Mac that runs macOS 15 with the 14.4 SDK installed.
#ifdef __OBJC__
#import <Metal/Metal.h>
#include <simd/simd.h>
#if __MAC_OS_X_VERSION_MAX_ALLOWED < 150000
typedef NS_ENUM(NSInteger, MTLMathMode) { MTLMathModeSafe = 0, MTLMathModeRelaxed = 1, MTLMathModeFast = 2 };
typedef NS_ENUM(NSInteger, MTLMathFloatingPointFunctions) { MTLMathFloatingPointFunctionsFast = 0, MTLMathFloatingPointFunctionsPrecise = 1 };
@interface MTLCompileOptions (Sdk15)
@property (readwrite, nonatomic) MTLMathMode mathMode;
@property (readwrite, nonatomic) MTLMathFloatingPointFunctions mathFloatingPointFunctions;
@end
#define MTLPipelineOptionBindingInfo MTLPipelineOptionArgumentInfo
typedef __attribute__((__ext_vector_type__(4))) _Float16 simd_half4;
#endif
#endif
