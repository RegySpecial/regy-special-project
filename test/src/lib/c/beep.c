#include "../../../src/definition/lib/c/audio/beep.h"
#include "../../../src/definition/main/c/console.h"
#include <sound/asound.h>
#include <sound/asequencer.h>

int main()
{
  bool beepExit = beep(1000, 100);

  if (!beepExit)
  {
    errorMessage("Failed to beep at frequency of %lu Hz and for %lu ms!", 1000, 100);
    return 1;
  }
  
  struct snd_pcm_info pcmInfo;
  struct snd_seq_port_info seqInfo;

  successMessage("Beep at frequency of %lu Hz and for %lu ms succeded!", 1000, 100);
  int pcm = open("/dev/snd/pcmC0D0c", O_RDONLY),
      seq = open("/dev/snd/seq", O_RDONLY);
  printf("%d\n", ioctl(pcm, SNDRV_PCM_IOCTL_INFO, &pcmInfo));
  printf("%d\n", ioctl(seq, SNDRV_SEQ_IOCTL_GET_PORT_INFO));
  printf("pcm name = %s\n", pcmInfo.name);
  printf("seq midi channels = %d\n", seqInfo.midi_channels);
  close(pcm);
  
  return 0;
}