// Fill out your copyright notice in the Description page of Project Settings.


#include "MyGameInstance.h"
#include "Binding.hpp"
#include "UEDataBinding.hpp"

UsingUClass(UMyGameInstance);
UsingCppType(TestStruct);
UsingContainer(TArray<TestStruct>);
UsingContainer(TArray<int>);


void UMyGameInstance::Init()
{
    Super::Init();

    GameScript = MakeShared<puerts::FJsEnv>(std::make_unique<puerts::DefaultJSModuleLoader>(TEXT("JavaScript")), std::make_shared<puerts::FDefaultLogger>(), 8080);
    // GameScript->WaitDebugger();
    TArray<TPair<FString, UObject *>> Arguments;
    Arguments.Add(TPair<FString, UObject *>(TEXT("GameInstance"), this));
    GameScript->Start("Main", Arguments);
}

void UMyGameInstance::OnStart()
{
    Super::OnStart();
    TArray<TestStruct> Param;
    Param.Emplace(10);
    TArray<int> Param2;
    Param2.Add(1);
    Param2.Add(2);
    Param2.Add(3);
    int param3 = 0;

    if (m_TestDelegate)
        m_TestDelegate(Param, Param2, param3);
    UE_LOG(LogTemp, Warning, TEXT("param=%d,param2[0]=%d,param2.length=%d,param3=%d"), Param[0].Data, Param2[0], Param2.Num(), param3);
}

void UMyGameInstance::Shutdown()
{
    Super::Shutdown();
    GameScript.Reset();
}

struct AutoRegisterForUMyGameInstance
{
    AutoRegisterForUMyGameInstance()
    {
        puerts::DefineClass<TestStruct>()
            .Constructor()
            .Property("Data", MakeProperty(&TestStruct::Data))
            .Register();
        RegisterTArray(TestStruct);
        RegisterTArray(int);
        puerts::DefineClass<UMyGameInstance>()
            .Property("TestDelegate", MakeProperty(&UMyGameInstance::m_TestDelegate))
            .Register();
    }
};

static AutoRegisterForUMyGameInstance _AutoRegisterForUMyGameInstance_;
