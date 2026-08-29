# create Bridges
sudo ip link add name br-attack type bridge
sudo ip link add name br-victim type bridge

sudo ip link set br-attack up
sudo ip link set br-victim up

# create TAP interfaces
sudo ip tuntap add mode tap dev tapa
sudo ip tuntap add mode tap dev tapb


# assign IP addresses to interfaces - same IPs as in VMs configured
sudo ip addr add 192.168.2.20/24 dev tapa
sudo ip addr add 192.168.3.20/24 dev tapb

# bring up all interfaces
sudo ip link set dev tapa up
sudo ip link set dev tapb up

#connect TAP to Bridge
sudo ip link set tapa master br-attack
sudo ip link set tapb master br-victim


#New:
# enable hairpin mode (CRITICAL)
#sudo ip link set tapa type bridge_slave hairpin on
#sudo ip link set tapb type bridge_slave hairpin on

# enable promiscuous mode
#sudo ip link set br-attack promisc on
#sudo ip link set br-victim promisc on
#sudo ip link set tapa promisc on
#sudo ip link set tapb promisc on
