Vagrant.configure("2") do |config|
  config.vm.box = "ubuntu/jammy64"

  config.vm.provider "virtualbox" do |vb|
    vb.memory = 1024
    vb.cpus = 1
  end

  config.vm.provision "shell", inline: <<-SHELL
    export DEBIAN_FRONTEND=noninteractive
    apt-get update -qq
    apt-get install -y -qq --no-install-recommends gcc libc6-dev make arping tcpdump
  SHELL

  config.vm.define "sniffer" do |m|
    m.vm.hostname = "sniffer"
    m.vm.network "private_network", ip: "192.168.56.10"
  end

  config.vm.define "client" do |m|
    m.vm.hostname = "client"
    m.vm.network "private_network", ip: "192.168.56.11"
  end
end