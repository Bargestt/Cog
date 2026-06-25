// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Framework/Application/IInputProcessor.h"

class FCogImguiContext;

class FCogInputProcessor : public IInputProcessor
{	
    FCogImguiContext* Context = nullptr;
    
public:
    explicit FCogInputProcessor(FCogImguiContext* Context)
        : Context(Context)
    {

    }
    virtual const TCHAR* GetDebugName() const override { return TEXT("CogInputProcessor"); }

    virtual void Tick(const float DeltaTime, FSlateApplication& SlateApp, TSharedRef<ICursor> Cursor) override { }

    virtual bool HandleKeyUpEvent(FSlateApplication& SlateApp, const FKeyEvent& InKeyEvent) override
    {
        return HandleKeyEvent(InKeyEvent, false);
    }
    
    virtual bool HandleKeyDownEvent(FSlateApplication& SlateApp, const FKeyEvent& InKeyEvent) override
    {       
        return HandleKeyEvent(InKeyEvent, true);
    }

    virtual bool HandleMouseButtonDoubleClickEvent(FSlateApplication& SlateApp, const FPointerEvent& MouseEvent) override
    {
        return false;
    }

    virtual bool HandleMouseButtonDownEvent(FSlateApplication& SlateApp, const FPointerEvent& MouseEvent) override
    {
        return false;
    }

    virtual bool HandleMouseButtonUpEvent(FSlateApplication& SlateApp, const FPointerEvent& MouseEvent) override
    {
        return false;
    }

    virtual bool HandleMouseWheelOrGestureEvent(FSlateApplication& SlateApp, const FPointerEvent& InWheelEvent, const FPointerEvent* InGestureEvent) override
    {
        return false;
    }	
public:
    bool HandleKeyEvent(const FKeyEvent& KeyEvent, bool bDown);
};
