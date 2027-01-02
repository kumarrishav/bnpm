#!/bin/bash
# Run 5 user-data, machine m1. Each machine takes a share of the fixtures and scenarios (the last
# argument of vlt-run.sh), uploads results to S3, and shuts down (terminating itself) when done.
# Run 5 used BNPM_REF=v0.4.3 for six fixtures and the run test; the Babylon.js re-run used v0.4.4
# on seven machines (out/vlt6), e.g. m1: vlt-run.sh m1 "babylon" "clean node_modules".
shutdown -h +720
mkdir -p /bench; cd /tmp
until curl -fsSL https://awscli.amazonaws.com/awscli-exe-linux-x86_64.zip -o aws.zip; do sleep 5; done
until command -v unzip >/dev/null; do apt-get update -q >/dev/null 2>&1; apt-get install -y -q unzip >/dev/null 2>&1 || sleep 10; done
unzip -q aws.zip && ./aws/install
export AWS_REGION=us-east-2 BNPM_REF=v0.4.3
B=s3://<your-results-bucket>
aws s3 cp --quiet $B/in/vlt5/vlt-setup.sh /bench/vlt-setup.sh
aws s3 cp --quiet $B/in/vlt5/vlt-run.sh /bench/vlt-run.sh
aws s3 cp --quiet $B/in/vlt5/add-bnpm.pl /bench/add-bnpm.pl
bash /bench/vlt-setup.sh file:///bench/add-bnpm.pl; ok=$?
aws s3 cp --quiet /var/log/vlt-setup.log $B/out/vlt5/setup-m1.log
[ $ok = 0 ] && [ -f /bench/READY ] && bash /bench/vlt-run.sh m1 "next svelte" "clean cache lockfile node_modules cache+lockfile cache+node_modules lockfile+node_modules cache+lockfile+node_modules ci add-singleton remove-singleton add-overlap remove-overlap"
echo "ALL DONE" | aws s3 cp --quiet - $B/out/vlt5/finished-m1.txt
shutdown -h now
