#include "../../../../definition/lib/c++/audio/mixer.hpp"

mixer::mixer(const char *mixerDriverPath)
{
  this->fileDescriptor = open(mixerDriverPath, O_RDONLY);
  if (fileDescriptor == -1)
    return;
  
  struct snd_seq_system_info seqSystemInfo;
  struct snd_seq_client_info seqClientInfo;
  
  if (ioctl(fileDescriptor, SNDRV_SEQ_IOCTL_SYSTEM_INFO, &seqSystemInfo) == -1)
    return;
  
  this->queues = seqSystemInfo.queues;
  this->channels = seqSystemInfo.channels;
  this->ports = seqSystemInfo.ports;
  this->currentClients = seqSystemInfo.cur_clients;
  this->currentQueues = seqSystemInfo.cur_queues;
  
  if (ioctl(fileDescriptor, SNDRV_SEQ_IOCTL_GET_CLIENT_INFO, &seqClientInfo) == -1)
    return;
}

mixer::~mixer()
{
  if (close(this->fileDescriptor) == -1)
    return;
}