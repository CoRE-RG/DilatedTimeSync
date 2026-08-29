# 1. Bring interfaces down
# It is best practice to set interfaces to 'down' before deletion.
sudo ip link set tapa down
sudo ip link set tapb down
sudo ip link set br-attack down
sudo ip link set br-victim down

# 2. Delete TAP interfaces
# This removes the persistent TAP devices from the system.
sudo ip tuntap del mode tap dev tapa
sudo ip tuntap del mode tap dev tapb

# 3. Delete Bridges
# Deleting the bridge will automatically clean up its master/slave associations.
sudo ip link delete br-attack type bridge
sudo ip link delete br-victim type bridge

echo "Teardown complete: Bridges and TAP interfaces removed."
