#ifndef SOUND
#define SOUND


  typedef struct __attribute__ ((__packed__)) WH
  {
    unsigned int ChunkID;
    unsigned int ChunkSize;
    unsigned int Format;
    unsigned int SubChunk1ID;
    unsigned int SubChunk1Size;
    unsigned short AudioFormat;
    unsigned short ChannelNr;
    unsigned int SampleRate;
    unsigned int ByteRate;
    unsigned short BlockAlign;
    unsigned short BitsPerSample;
    unsigned int SubChunk2ID;
    unsigned int SubChunk2Size;    
  }WAV_Header;



class Sound
{
private:
  float speedcounter;
public:
  
  bool loop;
  unsigned int loop_pos;
  unsigned int current_pos;
  
  unsigned int length;
  
  int volume;
  float speed;
  
  WAV_Header WH;
  signed char *SoundData;
  
  Sound* NextSound;

  Sound(char* FileName, int WantedSampleFreq);
  signed char GetSample(void);
  bool HasEnded(void);
  
  ~Sound();
};

class SoundHandler
{
public:
  Sound *mySounds[100];
  int NrOfSounds;
  
  SoundHandler();
  signed char GetSample(void);
  void Play(Sound *aSound);
  void Stop(Sound *aSound);
  void Stop(void);
  bool isPlaying(Sound *aSound);
};

#endif
