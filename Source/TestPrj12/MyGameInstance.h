// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "JsEnv.h"
#include "MyGameInstance.generated.h"


class TestStruct
{
public:
	int Data;
	TestStruct()
	{
		Data = 0;
	}
	TestStruct(int v)
	{
		Data = v;
		UE_LOG(LogTemp, Warning, TEXT("construct from int"));
	}
	TestStruct(const TestStruct &value)
	{
		Data = value.Data;
		UE_LOG(LogTemp, Warning, TEXT("copy construct"));
	}
	TestStruct(TestStruct &&value)
	{
		Data = value.Data;
		value.Data = 0;
		UE_LOG(LogTemp, Warning, TEXT("move construct"));
	}
	bool operator==(const TestStruct &value) const
	{
		return Data == value.Data;
	}
	TestStruct& operator=(const TestStruct& other)
    {
        Data = other.Data;
        UE_LOG(LogTemp, Warning, TEXT("copy assign"));
        return *this;
    }
};

typedef std::function<void(TArray<TestStruct> &, TArray<int> &, int&)> TestDelegate;

/**
 * 
 */
UCLASS()
class TESTPRJ12_API UMyGameInstance : public UGameInstance
{
	GENERATED_BODY()
protected:
	TSharedPtr<puerts::FJsEnv> GameScript;

	virtual void Init() override;

	virtual void OnStart() override;

	virtual void Shutdown() override;

public:
	TestDelegate m_TestDelegate;	
};
