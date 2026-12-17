#ifndef audioMixerHpp
#define audioMixerHpp
#include "../../c/audio/core.h"
#include <sound/asequencer.h>
class mixer
{
  private:
    int fileDescriptor,
        queues,			/* maximum queues count */
	      clients,			/* maximum clients count */
	      ports,			/* maximum ports per client */
	      channels,			/* maximum channels per port */
	      currentClients,		/* current clients */
	      currentQueues;			/* current queues */
	char reserved[24];
  public:
    mixer(const char *mixerDriverPath);
    ~mixer();
    inline int getFileDescriptor() const
    {
      return this->fileDescriptor;
    }
	  inline int getQueues() const
	  {
	    return this->queues;
	  }
      inline int getClients() const
	  {
      return this->clients;
	  }
    inline int getPorts() const
    {
      return this->ports;
    }
    inline int getChannels() const
    {
      return this->channels;
    }
    inline int getCurrentClients() const
    {
      return this->currentClients;
    }
    inline int getCurrentQueues() const
    {
      return this->currentQueues;
    }
};
#endif