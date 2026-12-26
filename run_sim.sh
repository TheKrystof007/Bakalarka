#!/bin/bash

# Cesta k simulátoru a tvému workspace
SIM_DIR="/opt/ros/jazzy/share/mrs_multirotor_simulator/tmux/mrs_one_drone"
WS_SETUP="$HOME/Bakalarka/software/ros_ws/install/setup.bash"

# 1. Spustí simulaci (pokud ještě neběží) na pozadí
cd "$SIM_DIR" || exit 1
./start.sh &

# 2. Počká pár sekund, než tmux session simulátoru naběhne
echo "Cekam na spusteni tmux session..."
for i in {1..15}; do
  SESSION=$(tmux list-sessions -F "#{session_name}" 2>/dev/null | head -n 1)
  if [ -n "$SESSION" ]; then
    break
  fi
  sleep 1
done

if [ -z "$SESSION" ]; then
  echo "Chyba: Nepodarilo se najit bezici tmux session."
  exit 1
fi

# 3. Přidá do běžící tmux session nové okno 'lidar_sim' a spustí tvůj uzel
tmux new-window -t "$SESSION" -n "lidar_sim" \
  "bash -c 'source /opt/ros/jazzy/setup.bash && source $WS_SETUP && ros2 run lidar_sim lidar_sim_node; exec bash'"

# 4. Připojí se zpět do okna simulace (pokud se script ještě nepřipojil)
tmux attach-session -t "$SESSION"
