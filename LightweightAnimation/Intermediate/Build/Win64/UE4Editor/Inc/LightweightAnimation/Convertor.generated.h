// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/ObjectMacros.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
#ifdef LIGHTWEIGHTANIMATION_Convertor_generated_h
#error "Convertor.generated.h already included, missing '#pragma once' in Convertor.h"
#endif
#define LIGHTWEIGHTANIMATION_Convertor_generated_h

#define LPFPS_Plugins_LightweightAnimation_Source_LightweightAnimation_Private_Dialogs_Convertor_Convertor_h_54_SPARSE_DATA
#define LPFPS_Plugins_LightweightAnimation_Source_LightweightAnimation_Private_Dialogs_Convertor_Convertor_h_54_RPC_WRAPPERS
#define LPFPS_Plugins_LightweightAnimation_Source_LightweightAnimation_Private_Dialogs_Convertor_Convertor_h_54_RPC_WRAPPERS_NO_PURE_DECLS
#define LPFPS_Plugins_LightweightAnimation_Source_LightweightAnimation_Private_Dialogs_Convertor_Convertor_h_54_INCLASS_NO_PURE_DECLS \
private: \
	static void StaticRegisterNativesUConvertor(); \
	friend struct Z_Construct_UClass_UConvertor_Statics; \
public: \
	DECLARE_CLASS(UConvertor, UObject, COMPILED_IN_FLAGS(0), CASTCLASS_None, TEXT("/Script/LightweightAnimation"), NO_API) \
	DECLARE_SERIALIZER(UConvertor)


#define LPFPS_Plugins_LightweightAnimation_Source_LightweightAnimation_Private_Dialogs_Convertor_Convertor_h_54_INCLASS \
private: \
	static void StaticRegisterNativesUConvertor(); \
	friend struct Z_Construct_UClass_UConvertor_Statics; \
public: \
	DECLARE_CLASS(UConvertor, UObject, COMPILED_IN_FLAGS(0), CASTCLASS_None, TEXT("/Script/LightweightAnimation"), NO_API) \
	DECLARE_SERIALIZER(UConvertor)


#define LPFPS_Plugins_LightweightAnimation_Source_LightweightAnimation_Private_Dialogs_Convertor_Convertor_h_54_STANDARD_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API UConvertor(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
	DEFINE_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(UConvertor) \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, UConvertor); \
DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(UConvertor); \
private: \
	/** Private move- and copy-constructors, should never be used */ \
	NO_API UConvertor(UConvertor&&); \
	NO_API UConvertor(const UConvertor&); \
public:


#define LPFPS_Plugins_LightweightAnimation_Source_LightweightAnimation_Private_Dialogs_Convertor_Convertor_h_54_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API UConvertor(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()) : Super(ObjectInitializer) { }; \
private: \
	/** Private move- and copy-constructors, should never be used */ \
	NO_API UConvertor(UConvertor&&); \
	NO_API UConvertor(const UConvertor&); \
public: \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, UConvertor); \
DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(UConvertor); \
	DEFINE_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(UConvertor)


#define LPFPS_Plugins_LightweightAnimation_Source_LightweightAnimation_Private_Dialogs_Convertor_Convertor_h_54_PRIVATE_PROPERTY_OFFSET
#define LPFPS_Plugins_LightweightAnimation_Source_LightweightAnimation_Private_Dialogs_Convertor_Convertor_h_51_PROLOG
#define LPFPS_Plugins_LightweightAnimation_Source_LightweightAnimation_Private_Dialogs_Convertor_Convertor_h_54_GENERATED_BODY_LEGACY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	LPFPS_Plugins_LightweightAnimation_Source_LightweightAnimation_Private_Dialogs_Convertor_Convertor_h_54_PRIVATE_PROPERTY_OFFSET \
	LPFPS_Plugins_LightweightAnimation_Source_LightweightAnimation_Private_Dialogs_Convertor_Convertor_h_54_SPARSE_DATA \
	LPFPS_Plugins_LightweightAnimation_Source_LightweightAnimation_Private_Dialogs_Convertor_Convertor_h_54_RPC_WRAPPERS \
	LPFPS_Plugins_LightweightAnimation_Source_LightweightAnimation_Private_Dialogs_Convertor_Convertor_h_54_INCLASS \
	LPFPS_Plugins_LightweightAnimation_Source_LightweightAnimation_Private_Dialogs_Convertor_Convertor_h_54_STANDARD_CONSTRUCTORS \
public: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


#define LPFPS_Plugins_LightweightAnimation_Source_LightweightAnimation_Private_Dialogs_Convertor_Convertor_h_54_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	LPFPS_Plugins_LightweightAnimation_Source_LightweightAnimation_Private_Dialogs_Convertor_Convertor_h_54_PRIVATE_PROPERTY_OFFSET \
	LPFPS_Plugins_LightweightAnimation_Source_LightweightAnimation_Private_Dialogs_Convertor_Convertor_h_54_SPARSE_DATA \
	LPFPS_Plugins_LightweightAnimation_Source_LightweightAnimation_Private_Dialogs_Convertor_Convertor_h_54_RPC_WRAPPERS_NO_PURE_DECLS \
	LPFPS_Plugins_LightweightAnimation_Source_LightweightAnimation_Private_Dialogs_Convertor_Convertor_h_54_INCLASS_NO_PURE_DECLS \
	LPFPS_Plugins_LightweightAnimation_Source_LightweightAnimation_Private_Dialogs_Convertor_Convertor_h_54_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


template<> LIGHTWEIGHTANIMATION_API UClass* StaticClass<class UConvertor>();

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID LPFPS_Plugins_LightweightAnimation_Source_LightweightAnimation_Private_Dialogs_Convertor_Convertor_h


#define FOREACH_ENUM_EOUTPUTFILETYPE(op) \
	op(Location) \
	op(Rotation) \
	op(Both) 
#define FOREACH_ENUM_EADDITIVEREFERENCEFRAME(op) \
	op(First) \
	op(Last) \
	op(Custom) 
#define FOREACH_ENUM_EFRAMESPACING(op) \
	op(Raw) \
	op(Uniform) 
#define FOREACH_ENUM_ECURVESOURCE(op) \
	op(Weapon) \
	op(Camera) 
PRAGMA_ENABLE_DEPRECATION_WARNINGS
