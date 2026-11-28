#pragma once

#include "JuceHeader.h"
#include "RNBO.h"
#include "RNBO_JuceAudioProcessor.h"
#include "KnobBinaryData.h"

// Disegna il knob usando il tuo PNG, ruotato in base al valore.
class KnobLookAndFeel : public LookAndFeel_V4
{
public:
    KnobLookAndFeel()
    {
        knobImage = ImageCache::getFromMemory (KnobBinaryData::knob_png,
                                               KnobBinaryData::knob_pngSize);
    }

    void drawRotarySlider (Graphics& g, int x, int y, int width, int height,
                           float sliderPosProportional,
                           float rotaryStartAngle, float rotaryEndAngle,
                           Slider&) override
    {
        if (knobImage.isNull())
            return;

        // Angolo attuale: va dall'angolo di partenza (-45) a quello di arrivo (+45).
        const float angle = rotaryStartAngle
                          + sliderPosProportional * (rotaryEndAngle - rotaryStartAngle);

        auto bounds = Rectangle<int> (x, y, width, height).toFloat();
        const float side = jmin (bounds.getWidth(), bounds.getHeight());
        auto target = bounds.withSizeKeepingCentre (side, side);

        auto transform = AffineTransform::scale (side / (float) knobImage.getWidth(),
                                                 side / (float) knobImage.getHeight())
                             .translated (target.getX(), target.getY())
                             .rotated (angle, target.getCentreX(), target.getCentreY());

        g.setImageResamplingQuality (Graphics::highResamplingQuality);
        g.drawImageTransformed (knobImage, transform);
    }

private:
    Image knobImage;
};

class CustomAudioEditor : public AudioProcessorEditor
{
public:
    CustomAudioEditor (RNBO::JuceAudioProcessor* const p, RNBO::CoreObject& rnboObject);
    ~CustomAudioEditor() override;
    void paint (Graphics& g) override;
    void resized() override;

private:
    RNBO::JuceAudioProcessor* _audioProcessor;
    RNBO::CoreObject&         _rnboObject;

    // Deve stare PRIMA degli slider, così viene distrutto per ultimo.
    KnobLookAndFeel _knobLookAndFeel;

    // Gli slider devono stare PRIMA degli attachment.
    Slider _oscillatorKnob;   // knob: -45 gradi = Cycle, +45 gradi = Saw
    Slider _volumeSlider;

    Label  _titleLabel;
    Label  _cycleLabel, _sawLabel;
    Label  _volumeLabel;

    SliderParameterAttachment _oscillatorAttachment;
    SliderParameterAttachment _volumeAttachment;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (CustomAudioEditor)
};
