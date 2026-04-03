#include "playlist_manager.h"
#include "song_manager.h"
#include <stdio.h>
#include <stdlib.h>

PlaylistNode* playlistHead = NULL;
PlaylistNode* playlistTail = NULL;
PlaylistNode* current = NULL;

void initPlaylist() {
    current = playlistHead;
}

void addSongToPlaylist(Song* song) {
    if (!song) return;
    PlaylistNode* node = (PlaylistNode*)malloc(sizeof(PlaylistNode));
    node->song = song;
    node->next = NULL;

    if (!playlistHead) {
        playlistHead = playlistTail = node;
        node->next = playlistHead; // circular
    } else {
        playlistTail->next = node;
        node->next = playlistHead;
        playlistTail = node;
    }

    printf("Song added to playlist!\n");
}

void removeSongFromPlaylist(int songId) {
    if (!playlistHead) return;
    PlaylistNode* temp = playlistHead;
    PlaylistNode* prev = playlistTail;
    do {
        if (temp->song->id == songId) {
            if (temp == playlistHead) playlistHead = temp->next;
            if (temp == playlistTail) playlistTail = prev;
            prev->next = temp->next;
            if (current == temp) current = temp->next;
            free(temp);
            printf("Song removed from playlist!\n");
            return;
        }
        prev = temp;
        temp = temp->next;
    } while (temp != playlistHead);
    printf("Song not found in playlist!\n");
}

void playNext() {
    if (!current) {
        current = playlistHead;
        if (!current) { printf("Playlist is empty.\n"); return; }
    } else current = current->next;

    printf("Playing: %s - %s (%02d:%02d)\n",
           current->song->title, current->song->artist,
           current->song->duration/60, current->song->duration%60);
}

void playPrevious() {
    if (!current) { printf("Playlist is empty.\n"); return; }
    PlaylistNode* temp = playlistHead;
    PlaylistNode* prev = playlistTail;

    while (temp->next != current) {
        prev = temp;
        temp = temp->next;
    }
    current = prev;

    printf("Playing: %s - %s (%02d:%02d)\n",
           current->song->title, current->song->artist,
           current->song->duration/60, current->song->duration%60);
}

void listPlaylist() {
    if (!playlistHead) { printf("Playlist is empty.\n"); return; }
    PlaylistNode* temp = playlistHead;
    int idx = 1;
    do {
        printf("%d. %s - %s (%02d:%02d)\n", idx++, temp->song->title, temp->song->artist,
               temp->song->duration/60, temp->song->duration%60);
        temp = temp->next;
    } while (temp != playlistHead);
}
