#include "AudioPlayer.h"

AudioPlayer::AudioPlayer()
{
    formatManager.registerBasicFormats();
}

AudioPlayer::~AudioPlayer()
{
    releaseResources();
}

void AudioPlayer::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    currentSampleRate = sampleRate;
    currentBlockSize = samplesPerBlock;
    transportSource.prepareToPlay (samplesPerBlock, sampleRate);
}

void AudioPlayer::releaseResources()
{
    transportSource.releaseResources();
}

bool AudioPlayer::loadFile (const juce::File& file)
{
    if (! file.existsAsFile())
        return false;

    auto* reader = formatManager.createReaderFor (file);
    if (reader == nullptr)
        return false;

    const juce::ScopedLock sl (lock);

    transportSource.stop();
    transportSource.setSource (nullptr);
    readerSource.reset();

    currentFile = file;
    estimatedBpm = estimateBpmFromReader (reader, file);
    readerSource = std::make_unique<juce::AudioFormatReaderSource> (reader, true);
    readerSource->setLooping (loop);

    transportSource.setSource (readerSource.get(), 0, nullptr, reader->sampleRate);
    if (currentSampleRate > 0.0)
        transportSource.prepareToPlay (currentBlockSize, currentSampleRate);

    return true;
}

void AudioPlayer::unloadFile()
{
    const juce::ScopedLock sl (lock);
    transportSource.stop();
    transportSource.setSource (nullptr);
    readerSource.reset();
    currentFile = juce::File();
    estimatedBpm = 0;
}

void AudioPlayer::play()
{
    const juce::ScopedLock sl (lock);
    transportSource.start();
}

void AudioPlayer::pause()
{
    const juce::ScopedLock sl (lock);
    transportSource.stop();
}

void AudioPlayer::stop()
{
    const juce::ScopedLock sl (lock);
    transportSource.stop();
    transportSource.setPosition (0.0);
}

void AudioPlayer::setLooping (bool shouldLoop)
{
    const juce::ScopedLock sl (lock);
    loop = shouldLoop;
    if (readerSource != nullptr)
        readerSource->setLooping (loop);
}

void AudioPlayer::setPosition (double positionInSeconds)
{
    const juce::ScopedLock sl (lock);
    transportSource.setPosition (positionInSeconds);
}

void AudioPlayer::setPositionRatio (double ratio0to1)
{
    const juce::ScopedLock sl (lock);
    auto length = getLengthInSeconds();
    if (length > 0.0)
    {
        auto pos = juce::jlimit (0.0, length, ratio0to1 * length);
        transportSource.setPosition (pos);
    }
}

bool AudioPlayer::isPlaying() const
{
    return transportSource.isPlaying();
}

bool AudioPlayer::isLooping() const
{
    return loop;
}

bool AudioPlayer::hasFileLoaded() const
{
    return readerSource != nullptr;
}

double AudioPlayer::getCurrentPosition() const
{
    return transportSource.getCurrentPosition();
}

double AudioPlayer::getLengthInSeconds() const
{
    return transportSource.getLengthInSeconds();
}

double AudioPlayer::getProgressRatio() const
{
    auto len = getLengthInSeconds();
    if (len <= 0.0)
        return 0.0;
    return juce::jlimit (0.0, 1.0, getCurrentPosition() / len);
}

juce::String AudioPlayer::getLoadedFileName() const
{
    return currentFile.getFileName();
}

int AudioPlayer::estimateBpmFromReader (juce::AudioFormatReader* reader, const juce::File& file)
{
    juce::ignoreUnused (file);
    if (reader == nullptr || reader->sampleRate <= 0.0 || reader->lengthInSamples <= 0)
        return 120;

    // 1. Check embedded metadata tags if available
    for (auto key : { "TBPM", "BPM", "tempo", "TMPO" })
    {
        auto val = reader->metadataValues.getValue (key, {}).getIntValue();
        if (val >= 50 && val <= 210)
            return val;
    }

    // 2. Fast onset-envelope autocorrelation over up to 24 seconds of audio
    const double sr = reader->sampleRate;
    const int hopSamples = std::max (1, static_cast<int> (sr * 0.01)); // 10ms frames -> 100 Hz envelope
    const int64_t maxSamples = std::min<int64_t> (reader->lengthInSamples, static_cast<int64_t> (sr * 24.0));
    const int64_t startSample = (reader->lengthInSamples > maxSamples * 2) ? (reader->lengthInSamples / 4) : 0;
    const int numFrames = static_cast<int> (maxSamples / hopSamples);
    if (numFrames < 200)
        return 120;

    juce::AudioBuffer<float> buf (1, hopSamples);
    std::vector<float> onset (static_cast<size_t> (numFrames), 0.0f);
    float prevEnergy = 0.0f;

    for (int f = 0; f < numFrames; ++f)
    {
        buf.clear();
        reader->read (&buf, 0, hopSamples, startSample + static_cast<int64_t> (f) * hopSamples, true, false);
        const float* data = buf.getReadPointer (0);
        double sum = 0.0;
        for (int i = 0; i < hopSamples; ++i)
            sum += static_cast<double> (data[i]) * static_cast<double> (data[i]);
        float energy = static_cast<float> (std::sqrt (sum / hopSamples));
        onset[static_cast<size_t> (f)] = std::max (0.0f, energy - prevEnergy);
        prevEnergy = energy;
    }

    // Autocorrelate lags corresponding to 70..170 BPM (at 100 Hz envelope rate)
    const int minLag = static_cast<int> (std::round (6000.0 / 170.0)); // ~35 frames
    const int maxLag = static_cast<int> (std::round (6000.0 / 70.0));  // ~86 frames
    int bestLag = 50; // 120 BPM
    double bestScore = -1.0;

    for (int lag = minLag; lag <= maxLag; ++lag)
    {
        double corr = 0.0;
        for (int i = 0; i < numFrames - lag; ++i)
            corr += static_cast<double> (onset[static_cast<size_t> (i)]) * static_cast<double> (onset[static_cast<size_t> (i + lag)]);

        if (corr > bestScore)
        {
            bestScore = corr;
            bestLag = lag;
        }
    }

    if (bestScore <= 1e-6)
        return 120;

    int bpm = static_cast<int> (std::round (6000.0 / static_cast<double> (bestLag)));
    while (bpm < 75) bpm *= 2;
    while (bpm > 165) bpm /= 2;
    return juce::jlimit (60, 180, bpm);
}

int AudioPlayer::getLoadedSampleRate() const
{
    if (readerSource != nullptr && readerSource->getAudioFormatReader() != nullptr)
        return static_cast<int> (readerSource->getAudioFormatReader()->sampleRate);
    return 0;
}

int AudioPlayer::getLoadedNumChannels() const
{
    if (readerSource != nullptr && readerSource->getAudioFormatReader() != nullptr)
        return static_cast<int> (readerSource->getAudioFormatReader()->numChannels);
    return 0;
}

bool AudioPlayer::getNextAudioBlock (juce::AudioBuffer<float>& buffer, int numSamples)
{
    const juce::ScopedTryLock stl (lock);
    if (! stl.isLocked())
        return false;

    if (! transportSource.isPlaying() || readerSource == nullptr)
        return false;

    juce::AudioSourceChannelInfo info (&buffer, 0, numSamples);
    transportSource.getNextAudioBlock (info);

    // Auto-loop / stop check if reached end
    if (! loop && transportSource.getCurrentPosition() >= transportSource.getLengthInSeconds() - 0.01)
    {
        transportSource.stop();
        transportSource.setPosition (0.0);
    }

    return true;
}

bool AudioPlayer::renderMasterToFile (const juce::File& outputFile,
                                      std::function<void(juce::AudioBuffer<float>&)> processCallback,
                                      std::function<void(float progress)> progressCallback)
{
    if (! currentFile.existsAsFile())
        return false;

    std::unique_ptr<juce::AudioFormatReader> reader (formatManager.createReaderFor (currentFile));
    if (reader == nullptr)
        return false;

    outputFile.deleteFile();
    std::unique_ptr<juce::FileOutputStream> outStream (outputFile.createOutputStream());
    if (outStream == nullptr)
        return false;

    juce::WavAudioFormat wavFormat;
    std::unique_ptr<juce::AudioFormatWriter> writer (wavFormat.createWriterFor (
        outStream.get(),
        reader->sampleRate,
        2,
        24,
        {},
        0));

    if (writer == nullptr)
        return false;

    // The writer owns the stream after createWriterFor succeeds
    outStream.release();

    const int blockSize = 1024;
    juce::AudioBuffer<float> blockBuffer (2, blockSize);
    auto totalSamples = reader->lengthInSamples;
    int64_t samplesRead = 0;

    while (samplesRead < totalSamples)
    {
        int samplesToRead = static_cast<int> (std::min<int64_t> (blockSize, totalSamples - samplesRead));
        blockBuffer.clear();

        reader->read (&blockBuffer, 0, samplesToRead, samplesRead, true, true);

        if (processCallback)
        {
            // Process block
            juce::AudioBuffer<float> activeView (blockBuffer.getArrayOfWritePointers(), 2, samplesToRead);
            processCallback (activeView);
        }

        writer->writeFromAudioSampleBuffer (blockBuffer, 0, samplesToRead);
        samplesRead += samplesToRead;

        if (progressCallback)
            progressCallback (static_cast<float> (samplesRead) / static_cast<float> (totalSamples));
    }

    if (progressCallback)
        progressCallback (1.0f);

    return true;
}
