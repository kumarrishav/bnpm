#!/bin/bash
# Fetches the benchmark scripts with this machine's IAM role (no expiring links), then sets up and runs.
mkdir -p /bench; cd /tmp
until curl -fsSL https://awscli.amazonaws.com/awscli-exe-linux-x86_64.zip -o aws.zip; do sleep 5; done
until command -v unzip >/dev/null; do apt-get update -q >/dev/null 2>&1; apt-get install -y -q unzip >/dev/null 2>&1 || sleep 10; done
unzip -q aws.zip && ./aws/install
B=s3://<your-results-bucket>
aws s3 cp --quiet $B/in/vlt2/vlt-setup.sh /bench/vlt-setup.sh
aws s3 cp --quiet $B/in/vlt2/vlt-run.sh /bench/vlt-run.sh
aws s3 cp --quiet $B/in/vlt2/add-bnpm.pl /bench/add-bnpm.pl
bash /bench/vlt-setup.sh file:///bench/add-bnpm.pl; ok=$?
aws s3 cp --quiet /var/log/vlt-setup.log $B/out/vlt2/setup-m1.log
[ $ok = 0 ] && [ -f /bench/READY ] && bash /bench/vlt-run.sh m1 "next" "clean cache lockfile node_modules cache+lockfile cache+node_modules lockfile+node_modules cache+lockfile+node_modules ci add-singleton remove-singleton add-overlap remove-overlap"  
aws s3 cp --quiet /var/log/vlt-setup.log $B/out/vlt2/setup-m1.log
