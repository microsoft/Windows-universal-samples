#include "pch.h"
#include <winrt/SDKTemplate.h>
#include "MainPage.h"
#include "SampleConfiguration.h"

#include "winrt/SDKTemplate.WRLInProcessWinRTComponent.h"

using namespace winrt;
using namespace winrt::Windows::Foundation::Collections;
using namespace SDKTemplate;

hstring implementation::MainPage::FEATURE_NAME()
{
    return L"WRL Windows Runtime Component";
}

IVector<Scenario> implementation::MainPage::scenariosInner = winrt::single_threaded_observable_vector<Scenario>(
{
    Scenario{ L"Using Custom Components", xaml_typename<SDKTemplate::WRLInProcessWinRTComponent::OvenClient>() },
    Scenario{ L"Using Custom Components (Implemented using WRL)", xaml_typename<SDKTemplate::WRLInProcessWinRTComponent::OvenClientWRL>() },
    Scenario{ L"Handling Windows Runtime Exceptions", xaml_typename<SDKTemplate::WRLInProcessWinRTComponent::CustomException>() },
    Scenario{ L"Handling Windows Runtime Exceptions (Implemented using WRL)", xaml_typename<SDKTemplate::WRLInProcessWinRTComponent::CustomExceptionWRL>() },
});
