#include "main.h"
#include "sound.h"

#define NOMINMAX
#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <memory>
#include <mutex>
#include <unordered_map>
#include <vector>
#include <xaudio2.h>

namespace
{
	struct WavSound
	{
		WAVEFORMATEX format = {};
		std::vector<unsigned char> audio;
	};

	struct ActiveSeVoice
	{
		IXAudio2SourceVoice* voice = nullptr;
		std::shared_ptr<WavSound> sound;
	};

	constexpr size_t MaxSeVoices = 256;

	IXAudio2* g_audio = nullptr;
	IXAudio2MasteringVoice* g_masterVoice = nullptr;
	IXAudio2SourceVoice* g_bgmVoice = nullptr;
	std::shared_ptr<WavSound> g_bgmSound;
	std::unordered_map<SoundItemId, std::shared_ptr<WavSound>> g_seCache;
	std::unordered_map<SoundItemId, std::shared_ptr<WavSound>> g_bgmCache;
	std::vector<ActiveSeVoice> g_activeSeVoices;
	std::mutex g_audioMutex;
	SoundItemId g_currentBgm = 0;
	float g_bgmVolume = 1.0f;
	bool g_isComInitialized = false;

	uint16_t readU16(const std::vector<unsigned char>& data, uint32_t offset)
	{
		if (offset + 2 > data.size()) return 0;
		return static_cast<uint16_t>(data[offset]) | (static_cast<uint16_t>(data[offset + 1]) << 8);
	}

	uint32_t readU32(const std::vector<unsigned char>& data, uint32_t offset)
	{
		if (offset + 4 > data.size()) return 0;
		return static_cast<uint32_t>(data[offset]) |
			(static_cast<uint32_t>(data[offset + 1]) << 8) |
			(static_cast<uint32_t>(data[offset + 2]) << 16) |
			(static_cast<uint32_t>(data[offset + 3]) << 24);
	}

	std::vector<unsigned char> readFileBytes(const char* path)
	{
		std::ifstream file(path, std::ios::binary);
		if (!file)
		{
			return {};
		}

		file.seekg(0, std::ios::end);
		std::streamsize size = file.tellg();
		file.seekg(0, std::ios::beg);

		std::vector<unsigned char> data(static_cast<size_t>(size));
		file.read(reinterpret_cast<char*>(data.data()), size);
		return data;
	}

	std::shared_ptr<WavSound> loadWavSound(const char* path)
	{
		std::vector<unsigned char> data = readFileBytes(path);
		if (data.size() < 44 || readU32(data, 0) != 0x46464952 || readU32(data, 8) != 0x45564157)
		{
			return nullptr;
		}

		WAVEFORMATEX format = {};
		uint32_t dataOffset = 0;
		uint32_t dataSize = 0;

		uint32_t chunkOffset = 12;
		while (chunkOffset + 8 <= data.size())
		{
			uint32_t chunkId = readU32(data, chunkOffset);
			uint32_t chunkSize = readU32(data, chunkOffset + 4);
			uint32_t chunkDataOffset = chunkOffset + 8;
			if (chunkDataOffset + chunkSize > data.size())
			{
				break;
			}

			if (chunkId == 0x20746D66 && chunkSize >= 16)
			{
				format.wFormatTag = readU16(data, chunkDataOffset);
				format.nChannels = readU16(data, chunkDataOffset + 2);
				format.nSamplesPerSec = readU32(data, chunkDataOffset + 4);
				format.nAvgBytesPerSec = readU32(data, chunkDataOffset + 8);
				format.nBlockAlign = readU16(data, chunkDataOffset + 12);
				format.wBitsPerSample = readU16(data, chunkDataOffset + 14);
				format.cbSize = 0;
			}
			else if (chunkId == 0x61746164)
			{
				dataOffset = chunkDataOffset;
				dataSize = chunkSize;
			}

			chunkOffset = chunkDataOffset + chunkSize + (chunkSize & 1);
		}

		if (format.wFormatTag != WAVE_FORMAT_PCM || format.nChannels == 0 || format.nSamplesPerSec == 0 ||
			format.wBitsPerSample != 16 || dataOffset == 0 || dataSize == 0)
		{
			return nullptr;
		}

		auto sound = std::make_shared<WavSound>();
		sound->format = format;
		sound->audio.assign(data.begin() + dataOffset, data.begin() + dataOffset + dataSize);
		return sound;
	}

	const char* getBgmWavPath(SoundItemId soundId)
	{
		switch (soundId)
		{
		case STRM_CYLINDER: return "rom/bgm_wav/cylinder.wav";
		case STRM_NIGHT_DRIVE: return "rom/bgm_wav/night-drive.wav";
		case TITLE: return "rom/bgm_wav/title.wav";
		case GAMEOVER: return "rom/bgm_wav/gameover.wav";
		case GAME: return "rom/bgm_wav/game.wav";
		case CLEAR: return "rom/bgm_wav/clear.wav";
		default: return nullptr;
		}
	}

	const char* getSeWavPath(SoundItemId soundId)
	{
		switch (soundId)
		{
		case WSD_DECISION24: return "rom/se_wav/WSD_DECISION24.wav";
		case WSD_WATER_DROP1: return "rom/se_wav/WSD_WATER_DROP1.wav";
		case WSD_WATER_DROP2: return "rom/se_wav/WSD_WATER_DROP2.wav";
		case WSD_STONE_BREAK1: return "rom/se_wav/WSD_STONE_BREAK1.wav";
		case WSD_VATTACK: return "rom/se_wav/WSD_VATTACK.wav";
		case WSD_VATTACK1: return "rom/se_wav/WSD_VATTACK1.wav";
		case WSD_VATTACK2: return "rom/se_wav/WSD_VATTACK2.wav";
		case WSD_VDEAD: return "rom/se_wav/WSD_VDEAD.wav";
		case WSD_VEXP: return "rom/se_wav/WSD_VEXP.wav";
		case WSD_VFIT: return "rom/se_wav/WSD_VFIT.wav";
		case WSD_3NOYATU: return "rom/se_wav/WSD_3NOYATU.wav";
		case WSD_AVILITY: return "rom/se_wav/WSD_AVILITY.wav";
		case WSD_EOKKAKE: return "rom/se_wav/WSD_EOKKAKE.wav";
		case WSD_ETRANP: return "rom/se_wav/WSD_ETRANP.wav";
		case WSD_EXP: return "rom/se_wav/WSD_EXP.wav";
		case WSD_HIT: return "rom/se_wav/WSD_HIT.wav";
		case WSD_INSIDE: return "rom/se_wav/WSD_INSIDE.wav";
		case WSD_EX: return "rom/se_wav/WSD_EX.wav";
		case WSD_VCLEAR: return "rom/se_wav/WSD_VCLEAR.wav";
		default: return nullptr;
		}
	}

	const std::array<SoundItemId, 6> BgmIds = {
		STRM_CYLINDER,
		STRM_NIGHT_DRIVE,
		TITLE,
		GAMEOVER,
		GAME,
		CLEAR
	};

	const std::array<SoundItemId, 19> SeIds = {
		WSD_DECISION24,
		WSD_WATER_DROP1,
		WSD_WATER_DROP2,
		WSD_STONE_BREAK1,
		WSD_VATTACK,
		WSD_VATTACK1,
		WSD_VATTACK2,
		WSD_VDEAD,
		WSD_VEXP,
		WSD_VFIT,
		WSD_3NOYATU,
		WSD_AVILITY,
		WSD_EOKKAKE,
		WSD_ETRANP,
		WSD_EXP,
		WSD_HIT,
		WSD_INSIDE,
		WSD_EX,
		WSD_VCLEAR
	};

	void destroyVoice(IXAudio2SourceVoice*& voice)
	{
		if (voice != nullptr)
		{
			voice->Stop(0);
			voice->FlushSourceBuffers();
			voice->DestroyVoice();
			voice = nullptr;
		}
	}

	void preloadSounds()
	{
		for (SoundItemId soundId : BgmIds)
		{
			const char* path = getBgmWavPath(soundId);
			if (path != nullptr)
			{
				g_bgmCache[soundId] = loadWavSound(path);
			}
		}

		for (SoundItemId soundId : SeIds)
		{
			const char* path = getSeWavPath(soundId);
			if (path != nullptr)
			{
				g_seCache[soundId] = loadWavSound(path);
			}
		}
	}

	void removeFinishedSeVoices()
	{
		for (auto it = g_activeSeVoices.begin(); it != g_activeSeVoices.end();)
		{
			XAUDIO2_VOICE_STATE state = {};
			it->voice->GetState(&state);
			if (state.BuffersQueued == 0)
			{
				IXAudio2SourceVoice* voice = it->voice;
				destroyVoice(voice);
				it = g_activeSeVoices.erase(it);
			}
			else
			{
				++it;
			}
		}
	}
}

void InitSound()
{
	std::lock_guard<std::mutex> lock(g_audioMutex);
	g_currentBgm = 0;
	g_bgmVolume = 1.0f;

	HRESULT comResult = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
	g_isComInitialized = comResult == S_OK || comResult == S_FALSE;
	if (FAILED(comResult) && comResult != RPC_E_CHANGED_MODE)
	{
		LOG("CoInitializeEx failed: 0x%08X\n", static_cast<unsigned int>(comResult));
	}

	HRESULT result = XAudio2Create(&g_audio, 0, XAUDIO2_DEFAULT_PROCESSOR);
	if (FAILED(result))
	{
		LOG("XAudio2Create failed: 0x%08X\n", static_cast<unsigned int>(result));
		g_audio = nullptr;
		return;
	}

	result = g_audio->CreateMasteringVoice(&g_masterVoice);
	if (FAILED(result))
	{
		LOG("CreateMasteringVoice failed: 0x%08X\n", static_cast<unsigned int>(result));
		g_audio->Release();
		g_audio = nullptr;
		return;
	}

	result = g_audio->StartEngine();
	if (FAILED(result))
	{
		LOG("XAudio2 StartEngine failed: 0x%08X\n", static_cast<unsigned int>(result));
	}

	// Windows版はWAVを全て先読みし、ゲーム中のデコードとI/Oをなくします。
	preloadSounds();
}
void UninitSound()
{
	std::lock_guard<std::mutex> lock(g_audioMutex);
	StopBGM();

	for (ActiveSeVoice& activeVoice : g_activeSeVoices)
	{
		destroyVoice(activeVoice.voice);
	}
	g_activeSeVoices.clear();

	if (g_masterVoice != nullptr)
	{
		g_masterVoice->DestroyVoice();
		g_masterVoice = nullptr;
	}

	if (g_audio != nullptr)
	{
		g_audio->StopEngine();
		g_audio->Release();
		g_audio = nullptr;
	}

	g_seCache.clear();
	g_bgmCache.clear();

	if (g_isComInitialized)
	{
		CoUninitialize();
		g_isComInitialized = false;
	}
}

void UpdateSound()
{
	std::lock_guard<std::mutex> lock(g_audioMutex);
	removeFinishedSeVoices();
}

void PlayBGM(SoundItemId soundId)
{
	std::lock_guard<std::mutex> lock(g_audioMutex);
	if (g_audio == nullptr || (g_currentBgm == soundId && g_bgmVoice != nullptr))
	{
		return;
	}

	StopBGM();
	auto found = g_bgmCache.find(soundId);
	if (found == g_bgmCache.end() || !found->second)
	{
		return;
	}

	g_bgmSound = found->second;
	if (FAILED(g_audio->CreateSourceVoice(&g_bgmVoice, &g_bgmSound->format)))
	{
		g_bgmVoice = nullptr;
		g_bgmSound.reset();
		return;
	}

	XAUDIO2_BUFFER buffer = {};
	buffer.AudioBytes = static_cast<UINT32>(g_bgmSound->audio.size());
	buffer.pAudioData = g_bgmSound->audio.data();
	buffer.Flags = XAUDIO2_END_OF_STREAM;
	buffer.LoopCount = XAUDIO2_LOOP_INFINITE;

	if (FAILED(g_bgmVoice->SubmitSourceBuffer(&buffer)))
	{
		destroyVoice(g_bgmVoice);
		g_bgmSound.reset();
		return;
	}

	g_bgmVoice->SetVolume(g_bgmVolume);
	g_bgmVoice->Start(0);
	g_currentBgm = soundId;
}

void StopBGM()
{
	destroyVoice(g_bgmVoice);
	g_bgmSound.reset();
	g_currentBgm = 0;
}

void SetVolumeBGM(float volume, int delayFrame)
{
	UNUSED(delayFrame);
	std::lock_guard<std::mutex> lock(g_audioMutex);
	if (volume < 0.0f) volume = 0.0f;
	if (volume > 1.0f) volume = 1.0f;
	g_bgmVolume = volume;
	if (g_bgmVoice != nullptr)
	{
		g_bgmVoice->SetVolume(g_bgmVolume);
	}
}

void PlaySE(SoundItemId soundId)
{
	std::lock_guard<std::mutex> lock(g_audioMutex);
	if (g_audio == nullptr)
	{
		return;
	}

	removeFinishedSeVoices();
	auto found = g_seCache.find(soundId);
	if (found == g_seCache.end() || !found->second)
	{
		return;
	}

	while (g_activeSeVoices.size() >= MaxSeVoices)
	{
		IXAudio2SourceVoice* voice = g_activeSeVoices.front().voice;
		destroyVoice(voice);
		g_activeSeVoices.erase(g_activeSeVoices.begin());
	}

	IXAudio2SourceVoice* voice = nullptr;
	std::shared_ptr<WavSound> sound = found->second;
	if (FAILED(g_audio->CreateSourceVoice(&voice, &sound->format)))
	{
		return;
	}

	XAUDIO2_BUFFER buffer = {};
	buffer.AudioBytes = static_cast<UINT32>(sound->audio.size());
	buffer.pAudioData = sound->audio.data();
	buffer.Flags = XAUDIO2_END_OF_STREAM;

	if (FAILED(voice->SubmitSourceBuffer(&buffer)))
	{
		destroyVoice(voice);
		return;
	}

	voice->Start(0);
	g_activeSeVoices.push_back({ voice, sound });
}
