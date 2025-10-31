#include <iostream>
#include <enet/enet.h>

int main(int argc, char const *argv[])
{
    if (enet_initialize() != 0) {
        fprintf(stderr, "An error occurred while initializing ENet.\n");
        return EXIT_FAILURE;
    }
    atexit(enet_deinitialize);

    ENetHost* client = enet_host_create(NULL, 1, 1, 0, 0);

    if (client == NULL) {
        fprintf(stderr, "An error occurred while trying to create an ENet client host.\n");
        return EXIT_FAILURE;
    }

    ENetAddress address;
    ENetEvent event;
    ENetPeer* peer;

    enet_address_set_host(&address, "localhost");
    address.port = 1234;

    peer = enet_host_connect(client, &address, 1, 0);
    if (peer == NULL){
        fprintf(stderr, "No available peers for initiating an ENet connection.\n");
        return EXIT_FAILURE;
    }

    if (enet_host_service(client, &event, 5000) > 0 &&
        event.type == ENET_EVENT_TYPE_CONNECT) {
        printf("Connection to localhost:1234 succeeded.\n");

    } else {
        enet_peer_reset(peer);
        printf("Connection to localhost:1234 failed.\n");

        //podemos voltar para a tela inicial por exemplo
        return EXIT_SUCCESS;
    }

    //game loop start
    while(enet_host_service(client, &event, 1000) > 0){
        switch(event.type){
            case ENET_EVENT_TYPE_RECEIVE:
                printf("A packet of length %u containing %s was received from %x:%u on channel %u.\n",
                    event.packet -> dataLength,
                    (char*)event.packet -> data,
                    event.peer -> address.host,
                    event.peer -> address.port,
                    event.channelID);
                break;
        }
    }

    //game loop end

    enet_peer_disconnect(peer, 0);

    while(enet_host_service(client, &event, 3000) > 0){
        switch(event.type){
            case ENET_EVENT_TYPE_RECEIVE:
                enet_packet_destroy(event.packet);
                break;
            case ENET_EVENT_TYPE_DISCONNECT:
                printf("Disconnection succeeded.");
                break;
        }
    }

    return EXIT_SUCCESS;
}
