#!/bin/bash

set -e

DEFAULT_SERVER_DIR="/Users/Shared/lab4_nfs_server"
CLIENT_DIR="/Volumes/lab4_nfs_client"
USER_ID="$(id -u)"
GROUP_ID="$(id -g)"

pause() {
    printf "\nPress Enter to continue..."
    read -r
}

ask_yes_no() {
    printf "%s [y/n]: " "$1"
    read -r answer
    case "$answer" in
        y|Y|yes|YES) return 0 ;;
        *) return 1 ;;
    esac
}

printf "========================================\n"
printf " Lab 4: Single-Machine NFS Demonstration\n"
printf "========================================\n"

while true; do
    printf "\nEnter the NFS server directory\n"
    printf "Press Enter to use %s: " "$DEFAULT_SERVER_DIR"
    read -r SERVER_DIR
    SERVER_DIR="${SERVER_DIR:-$DEFAULT_SERVER_DIR}"

    case "$SERVER_DIR" in
        /*)
            if printf "%s" "$SERVER_DIR" | grep -q '[[:space:]]'; then
                printf "Please choose a path without spaces.\n"
            elif [ "$SERVER_DIR" = "$CLIENT_DIR" ]; then
                printf "The server directory must differ from the client mount.\n"
            else
                break
            fi
            ;;
        *) printf "Please enter an absolute path beginning with /.\n" ;;
    esac
done

EXPORT_LINE="$SERVER_DIR -mapall=$USER_ID:$GROUP_ID localhost"

printf "\nServer directory: %s\n" "$SERVER_DIR"
printf "Client mount:     %s\n" "$CLIENT_DIR"
printf "Connection:       localhost\n"
printf "\nThe server stores the files.\n"
printf "The client accesses those files through an NFS mount.\n"

pause

printf "\nStep 1: Requesting administrator permission\n"
sudo -v
printf "Administrator permission granted.\n"

pause

printf "\nStep 2: Creating the server directory\n"
sudo mkdir -p "$SERVER_DIR"
sudo chown "$USER_ID:$GROUP_ID" "$SERVER_DIR"
ls -ld "$SERVER_DIR"

pause

printf "\nStep 3: Configuring the NFS export\n"
if sudo test -f /etc/exports && sudo grep -Fqx "$EXPORT_LINE" /etc/exports; then
    printf "The export is already configured.\n"
else
    printf "%s\n" "$EXPORT_LINE" | sudo tee -a /etc/exports >/dev/null
    printf "Export added to /etc/exports.\n"
fi
printf "\nCurrent export configuration:\n"
sudo cat /etc/exports

pause

printf "\nStep 4: Starting the NFS server\n"
sudo nfsd enable
sudo nfsd restart
printf "Waiting for the NFS service to become ready"
nfs_ready=false
for attempt in 1 2 3 4 5 6 7 8 9 10; do
    if showmount -e localhost >/tmp/lab4_nfs_exports.txt 2>/dev/null; then
        nfs_ready=true
        break
    fi
    printf "."
    sleep 1
done
printf "\n"

if [ "$nfs_ready" = false ]; then
    printf "NFS did not become ready.\n"
    sudo nfsd status
    sudo nfsd checkexports
    printf "Run the script again after correcting the error shown above.\n"
    exit 1
fi

printf "NFS server started successfully.\n"
cat /tmp/lab4_nfs_exports.txt

pause

printf "\nStep 5: Creating the client mount point\n"
sudo mkdir -p "$CLIENT_DIR"
ls -ld "$CLIENT_DIR"

pause

printf "\nStep 6: Mounting the export through NFS\n"
if mount | grep -Fq "on $CLIENT_DIR "; then
    printf "The NFS export is already mounted.\n"
else
    sudo mount_nfs -o resvport "localhost:$SERVER_DIR" "$CLIENT_DIR"
fi
mount | grep -F "$CLIENT_DIR"

pause

printf "\nStep 7: Creating a file through the NFS client\n"
printf "Enter a message to write from the client: "
read -r client_message
printf "%s\n" "$client_message" | sudo tee "$CLIENT_DIR/client.txt" >/dev/null
printf "\nReading the client file directly from the server directory:\n"
cat "$SERVER_DIR/client.txt"

pause

printf "\nStep 8: Creating a file directly on the NFS server\n"
printf "Enter a message to write from the server: "
read -r server_message
printf "%s\n" "$server_message" > "$SERVER_DIR/server.txt"
printf "\nReading the server file through the NFS client mount:\n"
cat "$CLIENT_DIR/server.txt"

pause

printf "\nStep 9: Comparing both directory views\n"
printf "\nServer directory:\n"
ls -l "$SERVER_DIR"
printf "\nClient mount:\n"
ls -l "$CLIENT_DIR"
printf "\nBoth paths show the same files because the client path is mounted through NFS.\n"

pause

printf "\nStep 10: Unmounting the NFS client\n"
if ask_yes_no "Do you want to unmount the client now?"; then
    sudo umount "$CLIENT_DIR"
    printf "Client unmounted successfully.\n"
else
    printf "The client remains mounted at %s.\n" "$CLIENT_DIR"
fi

printf "\nNFS demonstration completed successfully.\n"
printf "Files are stored in %s.\n" "$SERVER_DIR"
