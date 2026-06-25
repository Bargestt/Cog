// Fill out your copyright notice in the Description page of Project Settings.


#include "CogInputProcessor.h"

#include "CogImguiContext.h"
#include "CogImguiInputHelper.h"


bool FCogInputProcessor::HandleKeyEvent(const FKeyEvent& KeyEvent, bool bDown)
{
	FCogImGuiContextScope ImGuiContextScope(*Context);
	
	if (Context->GetEnableInput() == false)
	{
		return false;
	}

	// Handled by widget
	if (!KeyEvent.GetKey().IsGamepadKey())
	{
	    return false;
	}

	if (const UWorld* World = Context->GetGameViewport()->GetWorld())
	{
		if (const UPlayerInput* PlayerInput = FCogImguiInputHelper::GetPlayerInput(*World))
		{
			if (FCogImguiInputHelper::IsTopPriorityKeyEvent(*PlayerInput, KeyEvent))
			{
				return false;
			}
		}
	}

	ImGuiIO& IO = ImGui::GetIO();
	IO.AddKeyEvent(FCogImguiInputHelper::ToImKey(KeyEvent.GetKey()), bDown);
	IO.AddKeyEvent(ImGuiMod_Ctrl, KeyEvent.IsControlDown());
	IO.AddKeyEvent(ImGuiMod_Shift, KeyEvent.IsShiftDown());
	IO.AddKeyEvent(ImGuiMod_Alt, KeyEvent.IsAltDown());
	IO.AddKeyEvent(ImGuiMod_Super, KeyEvent.IsCommandDown());

	if (IO.WantCaptureKeyboard == false && Context->GetShareKeyboard())
	{
		return false;
	}

	// if (IO.WantTextInput == false)
	// {
	//     return false;
	// }

	return true;
}
