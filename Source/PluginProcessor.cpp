#include "PluginProcessor.h"
#include "PluginEditor.h"

namespace
{
constexpr float kMinGainDb = -12.0f;
constexpr float kMaxGainDb = 12.0f;
constexpr float kCenterGainDb = 0.0f;
constexpr float kDefaultGainDb = 0.0f;
constexpr float kBandQ = 1.0f;
constexpr double kSmoothingTimeSeconds = 0.02;

const std::array<const char*, FefeEQAudioProcessor::kNumBands> kBandParamIds {
    "band1", "band2", "band3", "band4", "band5"
};

const std::array<const char*, FefeEQAudioProcessor::kNumBands> kBandLabels {
    "Low", "Low-Mid", "Mid", "High-Mid", "High"
};

const std::array<float, FefeEQAudioProcessor::kNumBands> kBandFrequencies { 80.0f, 250.0f, 1000.0f, 4000.0f, 12000.0f };

float gainDbToProportion(float start, float end, float value)
{
    juce::ignoreUnused(end);

    if (value <= kCenterGainDb)
        return 0.5f * (value - start) / (kCenterGainDb - start);

    return 0.5f + 0.5f * (value - kCenterGainDb) / (kMaxGainDb - kCenterGainDb);
}

float proportionToGainDb(float start, float end, float proportion)
{
    juce::ignoreUnused(end);

    if (proportion <= 0.5f)
        return start + (proportion / 0.5f) * (kCenterGainDb - start);

    return kCenterGainDb + ((proportion - 0.5f) / 0.5f) * (kMaxGainDb - kCenterGainDb);
}

juce::NormalisableRange<float> createGainRange()
{
    juce::NormalisableRange<float> range { kMinGainDb, kMaxGainDb, proportionToGainDb, gainDbToProportion };
    range.interval = 0.1f;
    return range;
}

juce::String formatGainDb(float value)
{
    const juce::String sign = value > 0.0f ? "+" : "";
    return sign + juce::String(value, 1);
}
} // namespace

FefeEQAudioProcessor::FefeEQAudioProcessor()
    : AudioProcessor(BusesProperties()
                           .withInput("Input", juce::AudioChannelSet::stereo(), true)
                           .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "Parameters", createParameterLayout())
{
    for (auto& coeffs : bandCoefficients)
        coeffs = juce::dsp::IIR::Coefficients<float>::makePeakFilter(44100.0, 1000.0f, kBandQ, 1.0f);

    resetParametersToDefault();
}

FefeEQAudioProcessor::~FefeEQAudioProcessor() = default;

void FefeEQAudioProcessor::resetParameters()
{
    resetParametersToDefault();
}

void FefeEQAudioProcessor::resetParametersToDefault()
{
    for (const auto* paramId : kBandParamIds)
    {
        if (auto* param = apvts.getParameter(paramId))
            param->setValueNotifyingHost(param->convertTo0to1(kDefaultGainDb));
    }

    if (auto* outputParam = apvts.getParameter("output"))
        outputParam->setValueNotifyingHost(outputParam->convertTo0to1(kDefaultGainDb));
}

juce::AudioProcessorValueTreeState::ParameterLayout FefeEQAudioProcessor::createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    const auto gainRange = createGainRange();

    for (int band = 0; band < kNumBands; ++band)
    {
        layout.add(std::make_unique<juce::AudioParameterFloat>(
            juce::ParameterID { kBandParamIds[static_cast<size_t>(band)], 1 },
            kBandLabels[static_cast<size_t>(band)],
            gainRange,
            kDefaultGainDb,
            juce::AudioParameterFloatAttributes()
                .withLabel("dB")
                .withStringFromValueFunction(
                    [](float value, int)
                    {
                        return formatGainDb(value);
                    })));
    }

    layout.add(std::make_unique<juce::AudioParameterFloat>(
        juce::ParameterID { "output", 1 },
        "Output",
        gainRange,
        kDefaultGainDb,
        juce::AudioParameterFloatAttributes()
            .withLabel("dB")
            .withStringFromValueFunction(
                [](float value, int)
                {
                    return formatGainDb(value);
                })));

    return layout;
}

void FefeEQAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock)
{
    juce::ignoreUnused(samplesPerBlock);

    currentSampleRate = sampleRate;

    juce::dsp::ProcessSpec spec;
    spec.sampleRate = sampleRate;
    spec.maximumBlockSize = static_cast<juce::uint32>(samplesPerBlock);
    spec.numChannels = static_cast<juce::uint32>(getTotalNumOutputChannels());

    eqChain.prepare(spec);
    eqChain.reset();

    for (auto& smoothedGain : smoothedBandGains)
    {
        smoothedGain.reset(sampleRate, kSmoothingTimeSeconds);
        smoothedGain.setCurrentAndTargetValue(kDefaultGainDb);
    }

    smoothedOutputGain.reset(sampleRate, kSmoothingTimeSeconds);
    smoothedOutputGain.setCurrentAndTargetValue(kDefaultGainDb);

    updateAllBandCoefficients();
}

void FefeEQAudioProcessor::releaseResources() {}

bool FefeEQAudioProcessor::isBusesLayoutSupported(const BusesLayout& layouts) const
{
    const auto& mainInput = layouts.getMainInputChannelSet();
    const auto& mainOutput = layouts.getMainOutputChannelSet();

    if (mainInput != mainOutput)
        return false;

    return mainInput == juce::AudioChannelSet::mono() || mainInput == juce::AudioChannelSet::stereo();
}

void FefeEQAudioProcessor::updateBandCoefficients(int bandIndex, float gainDb)
{
    const float frequency = kBandFrequencies[static_cast<size_t>(bandIndex)];
    const float gain = juce::Decibels::decibelsToGain(gainDb);

    bandCoefficients[static_cast<size_t>(bandIndex)] =
        juce::dsp::IIR::Coefficients<float>::makePeakFilter(currentSampleRate, frequency, kBandQ, gain);

    switch (bandIndex)
    {
        case 0: eqChain.get<0>().coefficients = bandCoefficients[0]; break;
        case 1: eqChain.get<1>().coefficients = bandCoefficients[1]; break;
        case 2: eqChain.get<2>().coefficients = bandCoefficients[2]; break;
        case 3: eqChain.get<3>().coefficients = bandCoefficients[3]; break;
        case 4: eqChain.get<4>().coefficients = bandCoefficients[4]; break;
        default: break;
    }
}

void FefeEQAudioProcessor::updateAllBandCoefficients()
{
    for (int band = 0; band < kNumBands; ++band)
    {
        const float gainDb = apvts.getRawParameterValue(kBandParamIds[static_cast<size_t>(band)])->load();
        updateBandCoefficients(band, gainDb);
    }
}

float FefeEQAudioProcessor::readMonoSum(const juce::AudioBuffer<float>& buffer, int sampleIndex) const
{
    const int numChannels = getTotalNumInputChannels();
    if (numChannels <= 0)
        return 0.0f;

    float sum = 0.0f;

    for (int channel = 0; channel < numChannels; ++channel)
        sum += buffer.getSample(channel, sampleIndex);

    return sum / static_cast<float>(numChannels);
}

void FefeEQAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    for (int channel = getTotalNumInputChannels(); channel < getTotalNumOutputChannels(); ++channel)
        buffer.clear(channel, 0, buffer.getNumSamples());

    const int numSamples = buffer.getNumSamples();
    if (numSamples <= 0 || getTotalNumInputChannels() <= 0)
        return;

    for (int band = 0; band < kNumBands; ++band)
    {
        const float targetGainDb = apvts.getRawParameterValue(kBandParamIds[static_cast<size_t>(band)])->load();
        smoothedBandGains[static_cast<size_t>(band)].setTargetValue(targetGainDb);
        updateBandCoefficients(band, smoothedBandGains[static_cast<size_t>(band)].getCurrentValue());
    }

    const float targetOutputDb = apvts.getRawParameterValue("output")->load();
    smoothedOutputGain.setTargetValue(targetOutputDb);

    juce::AudioBuffer<float> inputCopy;
    inputCopy.makeCopyOf(buffer);

    juce::dsp::AudioBlock<float> block(buffer);
    juce::dsp::ProcessContextReplacing<float> context(block);
    eqChain.process(context);

    for (int sample = 0; sample < numSamples; ++sample)
    {
        const float inputSample = readMonoSum(inputCopy, sample);
        const float outputGain = juce::Decibels::decibelsToGain(smoothedOutputGain.getNextValue());

        float monoOutput = 0.0f;

        for (int channel = 0; channel < getTotalNumInputChannels(); ++channel)
        {
            const float processed = buffer.getSample(channel, sample) * outputGain;
            buffer.setSample(channel, sample, processed);
            monoOutput += processed;
        }

        monoOutput /= static_cast<float>(getTotalNumInputChannels());
        waveformCapture.push(inputSample, monoOutput);
    }

    for (int band = 0; band < kNumBands; ++band)
        smoothedBandGains[static_cast<size_t>(band)].skip(numSamples);
}

juce::AudioProcessorEditor* FefeEQAudioProcessor::createEditor()
{
    return new FefeEQAudioProcessorEditor(*this);
}

void FefeEQAudioProcessor::getStateInformation(juce::MemoryBlock& destData)
{
    const auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);
}

void FefeEQAudioProcessor::setStateInformation(const void* data, int sizeInBytes)
{
    if (wrapperType != wrapperType_Standalone)
    {
        std::unique_ptr<juce::XmlElement> xml(getXmlFromBinary(data, sizeInBytes));

        if (xml != nullptr && xml->hasTagName(apvts.state.getType()))
            apvts.replaceState(juce::ValueTree::fromXml(*xml));
    }

    if (wrapperType == wrapperType_Standalone)
        resetParametersToDefault();
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new FefeEQAudioProcessor();
}
