#ifndef JOURNALSTAT_H
#define JOURNALSTAT_H

struct journal_stats {
  int total_commits;
  int total_recoveries;
  int checksum_errors;
  int blocks_written;
  int blocks_installed;
  int bytes_logged;
  int group_commit_batches;
  int flush_barriers;
  int max_batch_size;
  int total_ops_batched;
};

#endif
