#pragma once
#include "WRLInProcessWinRTComponent.OvenClient.g.h"

#include "MainPage.h"

namespace winrt::SDKTemplate::WRLInProcessWinRTComponent::implementation
{
    struct OvenClient : OvenClientT<OvenClient>
    {
        OvenClient();

        void Start_Click(Windows::Foundation::IInspectable const& sender, Windows::UI::Xaml::RoutedEventArgs const& e);
        fire_and_forget BreadCompletedHandler1(Microsoft::SDKSamples::Kitchen::Oven const& oven, Microsoft::SDKSamples::Kitchen::BreadBakedEventArgs args);
        fire_and_forget BreadCompletedHandler2(Microsoft::SDKSamples::Kitchen::Oven const& oven, Microsoft::SDKSamples::Kitchen::BreadBakedEventArgs const& args);
        fire_and_forget BreadCompletedHandler3(Microsoft::SDKSamples::Kitchen::Oven const& oven, Microsoft::SDKSamples::Kitchen::BreadBakedEventArgs const& args);

        SDKTemplate::MainPage rootPage { MainPage::Current() };
        Microsoft::SDKSamples::Kitchen::Oven _myOven{ nullptr }; // keep around since this is an event source
        Microsoft::SDKSamples::Kitchen::Oven::BreadBaked_revoker _t1, _t2; // auto revoke tokens
    };
}

namespace winrt::SDKTemplate::WRLInProcessWinRTComponent::factory_implementation
{
    struct OvenClient : OvenClientT<OvenClient, implementation::OvenClient>
    {
    };
}
