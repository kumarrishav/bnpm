#!/bin/bash
# Run 2: reports setup results and failed scenarios, terminates each machine once its run log
# says ALL DONE (results are in S3 by then) and exits when none is left. Safe to restart.
export AWS_REGION=us-east-2
O=s3://<your-results-bucket>/out/vlt2; T=/tmp/reaper2; mkdir -p $T; touch $T/seen
while true; do
  for f in $(aws s3 ls $O/ 2>/dev/null | awk '{print $4}' | grep -E '^(setup-m[0-9]+\.log|log-m[0-9]+\.txt)$'); do
    aws s3 cp --quiet $O/$f $T/$f 2>/dev/null || continue
    case $f in
      setup-*) grep -qx "$f" $T/seen || { echo "$f" >> $T/seen; if grep -q 'touch /bench/READY' $T/$f; then echo "${f%.log}: setup OK"; else echo "${f%.log}: SETUP FAILED: $(tail -2 $T/$f | tr '\n' ' ' | cut -c1-200)"; fi; } ;;
      log-*) grep -E 'failed' $T/$f | while read -r l; do k="$f:$l"; grep -qxF "$k" $T/seen || { echo "$k" >> $T/seen; echo "${f#log-} $l" | sed 's/\.txt//'; }; done ;;
    esac
  done
  running=$(aws ec2 describe-instances --filters Name=tag:project,Values=bnpm-bench Name=instance-state-name,Values=pending,running --query 'Reservations[].Instances[].[InstanceId,Tags[?Key==`Name`]|[0].Value]' --output text)
  while read -r id name; do
    [ -z "$id" ] && continue
    n=${name#bnpm-vltbench2-}
    if [ -f $T/log-$n.txt ] && grep -q 'ALL DONE' $T/log-$n.txt; then
      aws ec2 terminate-instances --instance-ids $id >/dev/null && echo "$(date -u +%H:%M) $n finished; terminated $id"
    fi
  done <<< "$running"
  # Babylon: once every scenario has a result from any machine, the rest would be duplicates
  have=$(aws s3 ls $O/ 2>/dev/null | awk '{print $4}' | grep '^babylon--' | sed -e 's/^babylon--//' -e 's/--m[0-9]*\.tgz$//' -e 's/\.tgz$//' | sort -u)
  miss=0; for v in clean cache lockfile node_modules cache+lockfile cache+node_modules lockfile+node_modules cache+lockfile+node_modules ci add-singleton remove-singleton add-overlap remove-overlap; do echo "$have" | grep -qx -- "$v" || miss=$((miss+1)); done
  if [ $miss = 0 ]; then
    ids=$(aws ec2 describe-instances --filters Name=tag:Name,Values=bnpm-vltbench2-m2,bnpm-vltbench2-m4,bnpm-vltbench2-m9,bnpm-vltbench2-m10 Name=instance-state-name,Values=pending,running --query 'Reservations[].Instances[].InstanceId' --output text)
    [ -n "$ids" ] && aws ec2 terminate-instances --instance-ids $ids >/dev/null && echo "$(date -u +%H:%M) Babylon complete (all 13 scenarios); terminated $ids"
  fi
  left=$(aws ec2 describe-instances --filters Name=tag:project,Values=bnpm-bench Name=instance-state-name,Values=pending,running --query 'length(Reservations[].Instances[])' --output text)
  [ "$left" = "0" ] && { echo "$(date -u +%H:%M) all machines done and terminated"; exit 0; }
  sleep 120
done
