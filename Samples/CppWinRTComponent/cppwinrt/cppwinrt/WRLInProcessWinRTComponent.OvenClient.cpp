#include "pch.h"
#include "WRLInProcessWinRTComponent.OvenClient.h"
#include "WRLInProcessWinRTComponent.OvenClient.g.cpp"

namespace winrt::SDKTemplate::WRLInProcessWinRTComponent::implementation
{
    OvenClient::OvenClient()
    {
        InitializeComponent();
    }

    void OvenClient::Start_Click(
            winrt::Windows::Foundation::IInspectable const&,
            winrt::Windows::UI::Xaml::RoutedEventArgs const&) try
    {
        Microsoft::SDKSamples::Kitchen::Dimensions dimensions { 2, 2, 2 };

        // Component Creation
        if (!_myOven)
        {
            _myOven = Microsoft::SDKSamples::Kitchen::Oven(dimensions);
        }

        // Getters and setters are accessed using property syntax
        OvenClientOutput().Text(OvenClientOutput().Text() + L"Oven volume is: " + to_hstring(_myOven.Volume()) + L"\n");

        // Registering event listeners
        _t1 = _myOven.BreadBaked(auto_revoke_t{}, { this, &OvenClient::BreadCompletedHandler1 });
        _t2 = _myOven.BreadBaked(auto_revoke_t{}, { this, &OvenClient::BreadCompletedHandler2 });

        // C++ projections expose the tokens used to register and remove event handlers
        auto eventRegistrationToken = _myOven.BreadBaked({ this, &OvenClient::BreadCompletedHandler3 });
        _myOven.BreadBaked(eventRegistrationToken);

        // Bake a loaf of bread. This will trigger the BreadBaked event.
        _myOven.BakeBread(L"Sourdough");

        // Trigger the event again with a different preheat time
        _myOven.ConfigurePreheatTemperature(Microsoft::SDKSamples::Kitchen::OvenTemperature::High);
        _myOven.BakeBread(L"Wheat");
    }
    catch (...)
    {
        rootPage.NotifyUser(to_message(), NotifyType::ErrorMessage);
    }

    fire_and_forget OvenClient::BreadCompletedHandler1(
            Microsoft::SDKSamples::Kitchen::Oven const&,
            Microsoft::SDKSamples::Kitchen::BreadBakedEventArgs e)
    {
        // The server component is designed to raise events on the triggering thread
        // when running in-process.
        // For out-of-process components, MBM marshals events to the ASTA thread.
        // In both cases, this callback runs on the UI thread, so the following line
        // is merely defensive programming (with no significant performance overhead).
        co_await resume_foreground(Dispatcher());

        OvenClientOutput().Text(OvenClientOutput().Text() + L"Event Handler 1: Invoked\n");
        OvenClientOutput().Text(OvenClientOutput().Text() + L"Event Handler 1: Oven volume is: " + to_hstring(_myOven.Volume()) + L"\n");
        OvenClientOutput().Text(OvenClientOutput().Text() + L"Event Handler 1: Bread flavor is: " + e.Bread().Flavor() + L"\n");
    }

    fire_and_forget OvenClient::BreadCompletedHandler2(
            Microsoft::SDKSamples::Kitchen::Oven const&,
            Microsoft::SDKSamples::Kitchen::BreadBakedEventArgs const&)
    {
        // Same as above
        co_await resume_foreground(Dispatcher());

        OvenClientOutput().Text(OvenClientOutput().Text() + L"Event Handler 2: Invoked\n");
    }

    fire_and_forget OvenClient::BreadCompletedHandler3(
            Microsoft::SDKSamples::Kitchen::Oven const&,
            Microsoft::SDKSamples::Kitchen::BreadBakedEventArgs const&)
    {
        // Same as above
        co_await resume_foreground(Dispatcher());

        OvenClientOutput().Text(OvenClientOutput().Text() + L"Event Handler 3: Invoked\n");
    }
}
