#include "pch.h"
#include "WRLInProcessWinRTComponent.OvenClientWRL.h"
#include "WRLInProcessWinRTComponent.OvenClientWRL.g.cpp"

using namespace Microsoft::WRL;
using namespace Microsoft::WRL::Wrappers;

namespace winrt::SDKTemplate::WRLInProcessWinRTComponent::implementation
{

    OvenClientWRL::OvenClientWRL()
    {
        InitializeComponent();
    }

    void OvenClientWRL::Start_Click(
        winrt::Windows::Foundation::IInspectable const&,
        winrt::Windows::UI::Xaml::RoutedEventArgs const&)
    {
        try
        {
            HRESULT hr = S_OK;

            if (!_myOven)
            {
                ComPtr<ABI::Microsoft::SDKSamples::Kitchen::IOvenFactory> ovenFactory;
                // Component Creation: Get the activation factory
                hr = ::Windows::Foundation::GetActivationFactory(
                        HStringReference(RuntimeClass_Microsoft_SDKSamples_Kitchen_Oven).Get(),
                        &ovenFactory);
                if (FAILED(hr)) throw_hresult(hr);

                ABI::Microsoft::SDKSamples::Kitchen::Dimensions dimensions;
                dimensions.Width = 2;
                dimensions.Height = 2;
                dimensions.Depth = 2;

                // Component Creation: Call the factory method to produce an oven object
                hr = ovenFactory->CreateOven(dimensions, &_myOven);
                if (FAILED(hr)) throw_hresult(hr);
            }

            ComPtr<ABI::Microsoft::SDKSamples::Kitchen::IAppliance> myAppliance;
            hr = _myOven.As(&myAppliance);
            if (FAILED(hr)) throw_hresult(hr);

            // Getters and setters are accessed using the get_ or put_ methods
            double volume;
            hr = myAppliance->get_Volume(&volume);
            if (FAILED(hr)) throw_hresult(hr);

            OvenClientWRLOutput().Text(OvenClientWRLOutput().Text() + L"Oven volume is: " + to_hstring(volume) + L"\n");

            // Declare handlers for event callbacks
            auto handler1 = Callback<ABI::Windows::Foundation::ITypedEventHandler<ABI::Microsoft::SDKSamples::Kitchen::Oven*, ABI::Microsoft::SDKSamples::Kitchen::BreadBakedEventArgs*>>(
                [this](ABI::Microsoft::SDKSamples::Kitchen::IOven* pOven, ABI::Microsoft::SDKSamples::Kitchen::IBreadBakedEventArgs* args) -> HRESULT
            {
                HRESULT hr = S_OK;
                try
                {
                    // To append to the output text a C++\CX call is made. Catch any Windows Runtime exceptions and turn them into HRESULTS.
                    OvenClientWRLOutput().Text(OvenClientWRLOutput().Text() + L"Event Handler 1: Invoked\n");

                    ComPtr<ABI::Microsoft::SDKSamples::Kitchen::IAppliance> appliance;
                    hr = pOven->QueryInterface(IID_PPV_ARGS(&appliance));
                    if (FAILED(hr)) throw_hresult(hr);

                    double volume;
                    hr = appliance->get_Volume(&volume);
                    if (FAILED(hr)) throw_hresult(hr);

                    OvenClientWRLOutput().Text(OvenClientWRLOutput().Text() + L"Event Handler 1: Oven volume is: " + to_hstring(volume) + L"\n");

                    ComPtr<ABI::Microsoft::SDKSamples::Kitchen::IBread> bread;
                    hr = args->get_Bread(&bread);
                    if (FAILED(hr)) throw_hresult(hr);

                    hstring flavor;
                    hr = bread->get_Flavor((HSTRING*)put_abi(flavor));
                    if (FAILED(hr)) throw_hresult(hr);

                    OvenClientWRLOutput().Text(OvenClientWRLOutput().Text() + L"Event Handler 1: Bread flavor is: " + flavor + L"\n");
                }
                catch (...)
                {
                    hr = to_hresult();
                }
                return hr;
            });

            auto handler2 = Callback<ABI::Windows::Foundation::ITypedEventHandler<ABI::Microsoft::SDKSamples::Kitchen::Oven*, ABI::Microsoft::SDKSamples::Kitchen::BreadBakedEventArgs*>>(
                [this](ABI::Microsoft::SDKSamples::Kitchen::IOven*, ABI::Microsoft::SDKSamples::Kitchen::IBreadBakedEventArgs*) -> HRESULT
            {
                HRESULT hr = S_OK;
                try
                {
                    // To append to the output text a C++\CX call is made. Catch any Windows Runtime exceptions and turn them into HRESULTS.
                    OvenClientWRLOutput().Text(OvenClientWRLOutput().Text() + L"Event Handler 2: Invoked\n");
                }
                catch (...)
                {
                    hr = to_hresult();
                }
                return hr;
            });

            auto handler3 = Callback<ABI::Windows::Foundation::ITypedEventHandler<ABI::Microsoft::SDKSamples::Kitchen::Oven*, ABI::Microsoft::SDKSamples::Kitchen::BreadBakedEventArgs*>>(
                [this](ABI::Microsoft::SDKSamples::Kitchen::IOven*, ABI::Microsoft::SDKSamples::Kitchen::IBreadBakedEventArgs*) -> HRESULT
            {
                // Event handler 3 was removed and will not be invoked
                HRESULT hr = S_OK;
                try
                {
                    // To append to the output text a C++\CX call is made. Catch any Windows Runtime exceptions and turn them into HRESULTS.
                    OvenClientWRLOutput().Text(OvenClientWRLOutput().Text() + L"Event Handler 3: Invoked\n");
                }
                catch (...)
                {
                    hr = to_hresult();
                }
                return hr;
            });

            // Registering event listeners
            ::EventRegistrationToken token1;
            ::EventRegistrationToken token2;
            ::EventRegistrationToken token3;
            hr = _myOven->add_BreadBaked(handler1.Get(), &token1);
            if (FAILED(hr)) throw_hresult(hr);
            hr = _myOven->add_BreadBaked(handler2.Get(), &token2);
            if (FAILED(hr)) throw_hresult(hr);
            hr = _myOven->add_BreadBaked(handler3.Get(), &token3);
            if (FAILED(hr)) throw_hresult(hr);

            // Unregister from an event using the registration token
            hr = _myOven->remove_BreadBaked(token3);
            if (FAILED(hr)) throw_hresult(hr);

            // Bake a loaf of bread. This will trigger the BreadBaked event.
            hr = _myOven->BakeBread(HStringReference(L"Sourdough").Get());
            if (FAILED(hr)) throw_hresult(hr);

            // Trigger the event again with a different preheat time
            hr = _myOven->ConfigurePreheatTemperature(ABI::Microsoft::SDKSamples::Kitchen::OvenTemperature_High);
            if (FAILED(hr)) throw_hresult(hr);

            hr = _myOven->BakeBread(HStringReference(L"Wheat").Get());
            if (FAILED(hr)) throw_hresult(hr);
        }
        catch (...)
        {
            rootPage.NotifyUser(to_message(), NotifyType::ErrorMessage);
        }
    }
}
