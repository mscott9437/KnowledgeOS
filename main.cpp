#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>
#include <exception>
#include <limits>

#include <fstream>
#include <filesystem>
#include <cstdint>
#include <cstdio>
#include <system_error>

#include <chrono>
#include <ctime>
#include <iomanip>

#include <nlohmann/json.hpp>

namespace fs = std::filesystem;
using json = nlohmann::json;

// ==================================================
// SEMANTIC STATE
// ==================================================

struct SemanticState {
  std::string identity = "KnowledgeOS";
  std::string description = "Initial semantic runtime state";

  unsigned int revision = 0;
};

// ==================================================
// LINEAGE ANCHOR
// ==================================================

struct LineageAnchor {
  std::string id = "root";
  std::string branch_id = "main";

  SemanticState snapshot;
};

// ==================================================
// MUTATION RECORD
// ==================================================

struct MutationRecord {
  std::string id;
  std::string parent_record_id;

  unsigned int parent_revision = 0;
  unsigned int revision = 0;

  std::string branch_id;
  std::string property;

  std::string previous_value;
  std::string new_value;
};

// ==================================================
// CHECKPOINT
// ==================================================

struct Checkpoint {
  std::string id;
  std::string branch_id;

  unsigned int revision = 0;

  std::string mutation_record_id;

  SemanticState snapshot;
};

struct StorageMetadata {
    unsigned int format_version = 1;

    std::uint64_t generation = 0;

    std::string storage_status = "UNINITIALIZED";

    std::string last_saved = "NEVER";
    
    bool recovery_performed = false;
};

struct StoragePaths {
    fs::path directory = "data";

    fs::path primary =
        directory / "knowledgeos.json";

    fs::path backup =
        directory / "knowledgeos.backup.json";

    fs::path temporary =
        directory / "knowledgeos.tmp";
};

// ==================================================
// RUNTIME STATE
// ==================================================

struct RuntimeState {
    std::string name = "KnowledgeOS";
    std::string version = "0.6.0";

    bool running = true;

    unsigned int commands_processed = 0;

    std::string active_branch = "main";

    SemanticState semantic_state;

    LineageAnchor lineage_anchor;

    std::vector<MutationRecord> mutation_history;

    std::vector<Checkpoint> checkpoints;

    StorageMetadata storage;
    
    StoragePaths storage_paths;
};

// ==================================================
// COMMAND REGISTRY
// ==================================================

struct CommandRegistry;

using CommandHandler = void (*)(
    RuntimeState &,
    const CommandRegistry &,
    const std::string &
);

struct Command {
  std::string description;
  CommandHandler handler;
};

struct CommandRegistry {
  std::map<std::string, Command> entries;
};

// ==================================================
// FUNCTION DECLARATIONS
// ==================================================

bool validate_lineage(
    const RuntimeState& state,
    std::string& reason
);

bool save_runtime_state(
    RuntimeState& state,
    const StoragePaths& paths,
    std::string& reason
);

void display_help(const CommandRegistry &registry);

void to_json(json& j, const SemanticState& state) {
    j = {
        {"identity", state.identity},
        {"description", state.description},
        {"revision", state.revision}
    };
}

void from_json(const json& j, SemanticState& state) {
    state.identity = j.at("identity").get<std::string>();

    state.description =
        j.at("description").get<std::string>();

    state.revision =
        j.at("revision").get<unsigned int>();
}

void to_json(json& j, const LineageAnchor& anchor) {
    j = {
        {"id", anchor.id},
        {"branch_id", anchor.branch_id},
        {"snapshot", anchor.snapshot}
    };
}

void from_json(const json& j, LineageAnchor& anchor) {
    anchor.id = j.at("id").get<std::string>();

    anchor.branch_id =
        j.at("branch_id").get<std::string>();

    anchor.snapshot =
        j.at("snapshot").get<SemanticState>();
}

void to_json(json& j, const MutationRecord& record) {
    j = {
        {"id", record.id},
        {"parent_record_id", record.parent_record_id},
        {"parent_revision", record.parent_revision},
        {"revision", record.revision},
        {"branch_id", record.branch_id},
        {"property", record.property},
        {"previous_value", record.previous_value},
        {"new_value", record.new_value}
    };
}

void from_json(const json& j, MutationRecord& record) {
    record.id = j.at("id").get<std::string>();

    record.parent_record_id =
        j.at("parent_record_id").get<std::string>();

    record.parent_revision =
        j.at("parent_revision").get<unsigned int>();

    record.revision =
        j.at("revision").get<unsigned int>();

    record.branch_id =
        j.at("branch_id").get<std::string>();

    record.property =
        j.at("property").get<std::string>();

    record.previous_value =
        j.at("previous_value").get<std::string>();

    record.new_value =
        j.at("new_value").get<std::string>();
}

void to_json(json& j, const Checkpoint& checkpoint) {
    j = {
        {"id", checkpoint.id},
        {"branch_id", checkpoint.branch_id},
        {"revision", checkpoint.revision},
        {"mutation_record_id", checkpoint.mutation_record_id},
        {"snapshot", checkpoint.snapshot}
    };
}

void from_json(const json& j, Checkpoint& checkpoint) {
    checkpoint.id = j.at("id").get<std::string>();

    checkpoint.branch_id =
        j.at("branch_id").get<std::string>();

    checkpoint.revision =
        j.at("revision").get<unsigned int>();

    checkpoint.mutation_record_id =
        j.at("mutation_record_id").get<std::string>();

    checkpoint.snapshot =
        j.at("snapshot").get<SemanticState>();
}

// ==================================================
// COMMAND REGISTRATION
// ==================================================

void register_command(
    CommandRegistry &registry,
    const std::string &name,
    const std::string &description,
    CommandHandler handler) {

  registry.entries[name] = {description, handler};
}

// ==================================================
// STRING UTILITIES
// ==================================================

std::string trim(const std::string &value) {
  const std::string whitespace = " \t\n\r";

  const auto first = value.find_first_not_of(whitespace);

  if (first == std::string::npos) {
    return "";
  }

  const auto last = value.find_last_not_of(whitespace);

  return value.substr(first, last - first + 1);
}

// ==================================================
// SEMANTIC STATE INSPECTION
// ==================================================

void display_semantic_state(const RuntimeState &state) {

  const SemanticState &semantic = state.semantic_state;

  std::cout << std::endl;
  std::cout << "KnowledgeOS Semantic State" << std::endl;
  std::cout << "--------------------------" << std::endl;

  std::cout << "Identity: " << semantic.identity << std::endl;

  std::cout << "Description: "
            << semantic.description << std::endl;

  std::cout << "Revision: "
            << semantic.revision << std::endl;

  std::cout << "Active branch: "
            << state.active_branch << std::endl;

  std::cout << std::endl;
}

// ==================================================
// MUTATION GOVERNANCE
// ==================================================

bool apply_mutation(
    RuntimeState& state,
    const std::string& property,
    const std::string& new_value,
    const StoragePaths& paths) {

  // Validate property.

  if (property != "description") {
    std::cout << "Mutation rejected: unsupported property."
              << std::endl;

    return false;
  }

  // Validate new value.

  if (new_value.empty()) {
    std::cout << "Mutation rejected: value cannot be empty."
              << std::endl;

    return false;
  }

  // Capture previous value.

  const std::string previous_value =
      state.semantic_state.description;

  // Reject unnecessary mutations.

  if (previous_value == new_value) {
    std::cout << "Mutation rejected: state is unchanged."
              << std::endl;

    return false;
  }

  // Prevent revision overflow.

  if (state.semantic_state.revision ==
      std::numeric_limits<unsigned int>::max()) {

    std::cout << "Mutation rejected: revision limit reached."
              << std::endl;

    return false;
  }

  // Determine resulting revision.

  const unsigned int next_revision =
      state.semantic_state.revision + 1;

  // Prepare the new value.

  std::string committed_value = new_value;

  // Prepare mutation record.

  MutationRecord record;

  record.id =
      "mutation-" +
      std::to_string(state.mutation_history.size() + 1);

  // Establish causal parent.

  if (state.mutation_history.empty()) {
    record.parent_record_id = state.lineage_anchor.id;
  }
  else {
    record.parent_record_id =
        state.mutation_history.back().id;
  }

  record.parent_revision =
      state.semantic_state.revision;

  record.revision = next_revision;

  record.branch_id = state.active_branch;
  record.property = property;

  record.previous_value = previous_value;
  record.new_value = new_value;

	// Prepare a complete candidate runtime.
	
	RuntimeState candidate = state;
	
	// Add mutation to candidate history.
	
	try {
    	candidate.mutation_history.push_back(record);
	}
	catch (const std::exception&) {
    	std::cout << "Mutation rejected: unable to record mutation."
              	<< std::endl;
	
    	return false;
	}
	
	// Apply semantic change to candidate.
	
	candidate.semantic_state.description = new_value;
	
	candidate.semantic_state.revision = next_revision;
	
	// Verify candidate before persistence.
	
	std::string reason;
	
	if (!validate_lineage(candidate, reason)) {
	
    	std::cout << "Mutation rejected: candidate validation failed: "
              	<< reason << std::endl;
	
    	return false;
	}
	
	// Persist candidate before committing live state.
	
	if (!save_runtime_state(candidate, paths, reason)) {
	
    	std::cout << "Mutation rejected: persistence failed: "
              	<< reason << std::endl;
	
    	return false;
	}
	
	// Commit live state only after successful persistence.
	
	state.semantic_state.description.swap(
    	candidate.semantic_state.description
	);
	
	state.semantic_state.revision =
    	candidate.semantic_state.revision;
	
	state.mutation_history.swap(
    	candidate.mutation_history
	);

	state.storage = candidate.storage;

	std::cout << "Mutation accepted."
          	<< std::endl;
	
	std::cout << "Mutation ID: "
          	<< record.id << std::endl;
	
	std::cout << "Parent: "
          	<< record.parent_record_id << std::endl;
	
	std::cout << "Revision: "
          	<< state.semantic_state.revision << std::endl;
	
	return true;
}

bool reconstruct_semantic_state(
    const RuntimeState &state,
    SemanticState &reconstructed_state,
    std::string &reason) {

  const LineageAnchor &anchor = state.lineage_anchor;

  // Validate root anchor.

  if (anchor.id != "root") {
    reason = "Invalid root anchor identity.";
    return false;
  }

  if (anchor.snapshot.revision != 0) {
    reason = "Root anchor must begin at revision zero.";
    return false;
  }

  if (anchor.branch_id != state.active_branch) {
    reason = "Active branch does not match root lineage.";
    return false;
  }

  // Initialize reconstructed state from root.

  reconstructed_state = anchor.snapshot;

  unsigned int expected_revision =
      anchor.snapshot.revision;

  std::string expected_parent_id = anchor.id;

  // Replay mutation history.

  for (std::size_t i = 0;
       i < state.mutation_history.size();
       ++i) {

    const MutationRecord &record =
        state.mutation_history[i];

    const std::string expected_id =
        "mutation-" + std::to_string(i + 1);

    // Validate mutation identity.

    if (record.id != expected_id) {
      reason = "Mutation identity mismatch.";
      return false;
    }

    // Validate causal parent.

    if (record.parent_record_id != expected_parent_id) {
      reason = "Mutation parent relationship is invalid.";
      return false;
    }

    // Validate parent revision.

    if (record.parent_revision != expected_revision) {
      reason = "Mutation parent revision is invalid.";
      return false;
    }

    // Prevent revision overflow.

    if (expected_revision ==
        std::numeric_limits<unsigned int>::max()) {

      reason = "Lineage revision overflow.";
      return false;
    }

    // Validate resulting revision.

    if (record.revision != expected_revision + 1) {
      reason = "Mutation revision sequence is invalid.";
      return false;
    }

    // Validate branch.

    if (record.branch_id != anchor.branch_id) {
      reason = "Mutation branch relationship is invalid.";
      return false;
    }

    // Validate property.

    if (record.property != "description") {
      reason = "Mutation contains unsupported property.";
      return false;
    }

    // Validate previous value.

    if (record.previous_value !=
        reconstructed_state.description) {

      reason = "Mutation previous value does not match reconstructed state.";
      return false;
    }

    // Validate new value.

    if (record.new_value.empty()) {
      reason = "Mutation contains an empty value.";
      return false;
    }

    if (record.new_value ==
        reconstructed_state.description) {

      reason = "Mutation contains an unchanged value.";
      return false;
    }

    // Replay mutation.

    reconstructed_state.description = record.new_value;

    reconstructed_state.revision = record.revision;

    // Advance causal lineage.

    expected_revision = record.revision;

    expected_parent_id = record.id;
  }

  reason = "Semantic state reconstructed successfully.";

  return true;
}

bool validate_checkpoint(
    const RuntimeState& state,
    const Checkpoint& checkpoint,
    std::string& reason) {

    // Validate the complete mutation chain first.
    if (!validate_lineage(state, reason)) {
        reason = "Checkpoint rejected: mutation lineage is invalid. "
                 + reason;
        return false;
    }

    if (checkpoint.id.empty()) {
        reason = "Checkpoint ID cannot be empty.";
        return false;
    }

    if (checkpoint.branch_id != state.active_branch) {
        reason = "Checkpoint branch does not match active branch.";
        return false;
    }

    if (checkpoint.revision >
        state.semantic_state.revision) {

        reason = "Checkpoint revision exceeds current revision.";
        return false;
    }

    SemanticState reconstructed =
        state.lineage_anchor.snapshot;

    unsigned int expected_revision =
        reconstructed.revision;

    std::string expected_parent_id =
        state.lineage_anchor.id;

    std::string expected_mutation_id =
        state.lineage_anchor.id;

    // Validate a checkpoint at the root revision.
    if (checkpoint.revision == expected_revision) {

        if (checkpoint.mutation_record_id !=
                expected_mutation_id ||
            checkpoint.snapshot.identity !=
                reconstructed.identity ||
            checkpoint.snapshot.description !=
                reconstructed.description ||
            checkpoint.snapshot.revision !=
                reconstructed.revision) {

            reason = "Root checkpoint snapshot mismatch.";
            return false;
        }

        reason = "Root checkpoint verified.";
        return true;
    }

    // Replay the mutation chain up to the checkpoint revision.
    bool target_revision_found = false;

    for (std::size_t i = 0;
         i < state.mutation_history.size();
         ++i) {

        const MutationRecord& record =
            state.mutation_history[i];

        const std::string expected_id =
            "mutation-" + std::to_string(i + 1);

        if (record.id != expected_id) {
            reason = "Mutation identity mismatch during checkpoint replay.";
            return false;
        }

        if (record.parent_record_id != expected_parent_id) {
            reason = "Mutation parent relationship is invalid.";
            return false;
        }

        if (record.parent_revision != expected_revision) {
            reason = "Mutation parent revision is invalid.";
            return false;
        }

        if (expected_revision ==
            std::numeric_limits<unsigned int>::max()) {

            reason = "Revision overflow during checkpoint replay.";
            return false;
        }

        if (record.revision != expected_revision + 1) {
            reason = "Mutation revision sequence is invalid.";
            return false;
        }

        if (record.branch_id != checkpoint.branch_id) {
            reason = "Mutation branch mismatch.";
            return false;
        }

        if (record.property != "description") {
            reason = "Unsupported mutation property.";
            return false;
        }

        if (record.previous_value != reconstructed.description) {
            reason = "Mutation previous value mismatch.";
            return false;
        }

        if (record.new_value.empty()) {
            reason = "Mutation contains an empty new value.";
            return false;
        }

        if (record.new_value == reconstructed.description) {
            reason = "Mutation contains an unchanged value.";
            return false;
        }

        // Apply the validated mutation.
        reconstructed.description = record.new_value;
        reconstructed.revision = record.revision;

        expected_revision = record.revision;
        expected_parent_id = record.id;
        expected_mutation_id = record.id;

        if (expected_revision == checkpoint.revision) {
            target_revision_found = true;
            break;
        }
    }

    if (!target_revision_found) {
        reason = "Checkpoint revision was not found in mutation history.";
        return false;
    }

    // Compare every snapshot field.
    if (checkpoint.mutation_record_id != expected_mutation_id ||
        checkpoint.snapshot.identity != reconstructed.identity ||
        checkpoint.snapshot.description != reconstructed.description ||
        checkpoint.snapshot.revision != reconstructed.revision) {

        reason = "Checkpoint does not match reconstructed history.";
        return false;
    }

    reason = "Checkpoint verified against complete semantic lineage.";
    return true;
}

bool validate_all_checkpoints(
    const RuntimeState& state,
    std::string& reason) {

    for (std::size_t i = 0;
         i < state.checkpoints.size();
         ++i) {

        const Checkpoint& checkpoint =
            state.checkpoints[i];

        const std::string expected_id =
            "checkpoint-" + std::to_string(i + 1);

        if (checkpoint.id != expected_id) {
            reason = "Checkpoint ID sequence is invalid. Expected "
                     + expected_id + ".";
            return false;
        }

        if (!validate_checkpoint(state, checkpoint, reason)) {
            reason = "Checkpoint " + checkpoint.id
                     + " is invalid: " + reason;
            return false;
        }
    }

    reason = "All checkpoint IDs and snapshots are valid.";
    return true;
}

void checkpoint_inspect_handler(
    RuntimeState& state,
    const CommandRegistry& registry,
    const std::string& arguments) {

    (void)registry;

    const std::string id = trim(arguments);

    if (id.empty()) {
        std::cout << "Usage: checkpoint-inspect <checkpoint-id>"
                  << std::endl;
        return;
    }

    for (const auto& checkpoint : state.checkpoints) {
        if (checkpoint.id == id) {
            std::cout << "\nCheckpoint Details\n";
            std::cout << "------------------\n";
            std::cout << "ID: " << checkpoint.id << std::endl;
            std::cout << "Branch: " << checkpoint.branch_id << std::endl;
            std::cout << "Revision: " << checkpoint.revision << std::endl;
            std::cout << "Mutation record: "
                      << checkpoint.mutation_record_id << std::endl;
            std::cout << "Identity: "
                      << checkpoint.snapshot.identity << std::endl;
            std::cout << "Description: "
                      << checkpoint.snapshot.description << std::endl;
            return;
        }
    }

    std::cout << "Checkpoint not found: " << id << std::endl;
}

void checkpoint_validate_handler(
    RuntimeState& state,
    const CommandRegistry& registry,
    const std::string& arguments) {

    (void)registry;

    const std::string id = trim(arguments);

    if (id.empty()) {
        std::cout << "Usage: checkpoint-validate <checkpoint-id>"
                  << std::endl;
        return;
    }

    for (const auto& checkpoint : state.checkpoints) {
        if (checkpoint.id == id) {
            std::string reason;

            if (validate_checkpoint(state, checkpoint, reason)) {
                std::cout << "Checkpoint status: VERIFIED" << std::endl;
            } else {
                std::cout << "Checkpoint status: INVALID" << std::endl;
            }

            std::cout << "Result: " << reason << std::endl;
            return;
        }
    }

    std::cout << "Checkpoint not found: " << id << std::endl;
}
       
// ==================================================
// RECONSTRUCTION VALIDATION
// ==================================================

bool validate_lineage(
    const RuntimeState &state,
    std::string &reason) {

  SemanticState reconstructed_state;

  // Reconstruct state from canonical lineage.

  if (!reconstruct_semantic_state(
          state,
          reconstructed_state,
          reason)) {

    return false;
  }

  // Validate semantic identity.

  if (state.semantic_state.identity !=
      reconstructed_state.identity) {

    reason = "Semantic identity continuity is broken.";
    return false;
  }

  // Validate description.

  if (state.semantic_state.description !=
      reconstructed_state.description) {

    reason = "Current semantic state does not match reconstruction.";
    return false;
  }

  // Validate revision.

  if (state.semantic_state.revision !=
      reconstructed_state.revision) {

    reason = "Current revision does not match reconstruction.";
    return false;
  }

  reason = "Reconstruction matches current semantic state.";

  return true;
}

json serialize_runtime(const RuntimeState& state) {
    return {
        {"application", "KnowledgeOS"},
        {"format_version", 1},
        {"runtime_version", state.version},

        {"active_branch", state.active_branch},

        {"semantic_state", state.semantic_state},

        {"lineage_anchor", state.lineage_anchor},

        {"mutation_history", state.mutation_history},

        {"checkpoints", state.checkpoints},

        {"storage_metadata", {
    			{"generation", state.storage.generation},
    			{"last_saved", state.storage.last_saved},
    			{"recovery_performed", state.storage.recovery_performed}
				}}
    };
}

bool deserialize_runtime(
    const json& document,
    RuntimeState& state,
    std::string& reason) {

    try {
        if (document.at("application").get<std::string>()
            != "KnowledgeOS") {

            reason = "Invalid storage application identity.";
            return false;
        }

        if (document.at("format_version").get<unsigned int>()
            != 1) {

            reason = "Unsupported storage format version.";
            return false;
        }

        RuntimeState candidate = state;

        candidate.active_branch =
            document.at("active_branch").get<std::string>();

        candidate.semantic_state =
            document.at("semantic_state").get<SemanticState>();

        candidate.lineage_anchor =
            document.at("lineage_anchor").get<LineageAnchor>();

        candidate.mutation_history =
            document.at("mutation_history")
                .get<std::vector<MutationRecord>>();

        candidate.checkpoints =
            document.at("checkpoints")
                .get<std::vector<Checkpoint>>();

				candidate.storage.format_version = 1;
				candidate.storage.storage_status = "LOADED";
				
				// Read storage metadata when available.
				// This also permits loading older 0.6.0 documents
				// that were created before generation tracking.
				
				if (document.contains("storage_metadata")) {
				
    				const json& metadata =
        				document.at("storage_metadata");
				
    				candidate.storage.generation =
        				metadata.value<std::uint64_t>("generation", 0);
				
    				candidate.storage.last_saved =
        				metadata.value<std::string>("last_saved", "UNKNOWN");
        				
        		candidate.storage.recovery_performed =
    					metadata.value<bool>("recovery_performed", false);
				}
				else {
    				candidate.storage.generation = 0;
    				candidate.storage.last_saved = "UNKNOWN";
    				candidate.storage.recovery_performed = false;
				}

        // Validate before replacing live state.

        if (!validate_lineage(candidate, reason)) {
            return false;
        }

				if (!validate_all_checkpoints(candidate, reason)) {
    				return false;
				}

        state.active_branch.swap(candidate.active_branch);

        std::swap(state.semantic_state, candidate.semantic_state);

        std::swap(state.lineage_anchor, candidate.lineage_anchor);

        state.mutation_history.swap(candidate.mutation_history);

        state.checkpoints.swap(candidate.checkpoints);
        
				state.storage = candidate.storage;
				
        reason = "Persistent semantic state loaded successfully.";

        return true;
    }
    catch (const std::exception& error) {
        reason = std::string("Storage deserialization failed: ")
                 + error.what();

        return false;
    }
}

std::string current_utc_timestamp() {

    const std::time_t now =
        std::chrono::system_clock::to_time_t(
            std::chrono::system_clock::now()
        );

    std::tm* utc_time = std::gmtime(&now);

    if (utc_time == nullptr) {
        return "UNKNOWN";
    }

    std::ostringstream stream;

    stream << std::put_time(
        utc_time,
        "%Y-%m-%dT%H:%M:%SZ"
    );

    return stream.str();
}

bool read_runtime_file(
    const fs::path& file_path,
    const RuntimeState& base_state,
    RuntimeState& loaded_state,
    std::string& reason) {

    try {

        if (!fs::exists(file_path)) {
            reason = "File does not exist: "
                     + file_path.string();
            return false;
        }

        std::ifstream file(
            file_path,
            std::ios::binary
        );

        if (!file) {
            reason = "Unable to open file: "
                     + file_path.string();
            return false;
        }

        json document;
        file >> document;

        loaded_state = base_state;

        if (!deserialize_runtime(
                document,
                loaded_state,
                reason)) {

            return false;
        }

        reason = "File independently validated: "
                 + file_path.string();

        return true;
    }
    catch (const std::exception& error) {

        reason = "File validation failed for "
                 + file_path.string()
                 + ": "
                 + error.what();

        return false;
    }
}

bool save_runtime_state(
    RuntimeState& state,
    const StoragePaths& paths,
    std::string& reason) {

    const StorageMetadata previous_metadata =
        state.storage;

    try {

        fs::create_directories(paths.directory);

        // Validate the existing primary before backing it up.
        if (fs::exists(paths.primary)) {

            RuntimeState existing_primary = state;

            std::string validation_reason;

            if (!read_runtime_file(
                    paths.primary,
                    state,
                    existing_primary,
                    validation_reason)) {

                reason = "Save refused: existing primary is invalid. "
                         + validation_reason;

                return false;
            }

            // Prevent overwriting a newer external version.
            if (existing_primary.storage.generation !=
                state.storage.generation) {

                reason =
                    "Save refused: runtime generation does not match "
                    "the existing primary file.";

                return false;
            }
        }

        // Prevent generation overflow.
        if (state.storage.generation ==
            std::numeric_limits<std::uint64_t>::max()) {

            reason = "Storage generation limit reached.";
            return false;
        }

        // Prepare new storage metadata.
        state.storage.generation++;

        state.storage.last_saved =
            current_utc_timestamp();

        state.storage.storage_status = "SAVING";

        const json document =
            serialize_runtime(state);

        // Write the complete document to a temporary file
        // in the same directory as the primary.
        {
            std::ofstream file(
                paths.temporary,
                std::ios::binary | std::ios::trunc
            );

            if (!file) {
                state.storage = previous_metadata;
                reason = "Unable to open temporary storage file.";
                return false;
            }

            file << document.dump(4);
            file.flush();

            if (!file) {
                state.storage = previous_metadata;
                reason = "Unable to write complete storage document.";
                return false;
            }
        }

        // Verify the temporary document before installation.
        RuntimeState temporary_candidate = state;

        std::string temporary_reason;

        if (!read_runtime_file(
                paths.temporary,
                state,
                temporary_candidate,
                temporary_reason)) {

            state.storage = previous_metadata;

            reason = "Temporary storage verification failed: "
                     + temporary_reason;

            return false;
        }

        // Preserve only a validated primary as the backup.
        if (fs::exists(paths.primary)) {

            fs::copy_file(
                paths.primary,
                paths.backup,
                fs::copy_options::overwrite_existing
            );
        }

        // Atomically replace primary on the target Linux filesystem.
        std::error_code error;

        fs::rename(
            paths.temporary,
            paths.primary,
            error
        );

        if (error) {

            state.storage = previous_metadata;

            reason = "Unable to replace primary storage: "
                     + error.message();

            return false;
        }

        state.storage.storage_status = "SAVED";

        reason = "Persistent state saved successfully.";

        return true;
    }
    catch (const std::exception& error) {

        state.storage = previous_metadata;

        reason = std::string("Storage write failed: ")
                 + error.what();

        return false;
    }
}

bool load_runtime_state(
    RuntimeState& state,
    const StoragePaths& paths,
    std::string& reason) {

    if (!fs::exists(paths.primary)) {
        reason = "Persistent storage does not exist.";
        return false;
    }

    try {
        std::ifstream file(
            paths.primary,
            std::ios::binary
        );

        if (!file) {
            reason = "Unable to open persistent storage.";
            return false;
        }

        json document;

        file >> document;

        return deserialize_runtime(
            document,
            state,
            reason
        );
    }
    catch (const std::exception& error) {
        reason = std::string("Storage loading failed: ")
                 + error.what();

        return false;
    }
}

bool recover_primary_from_backup(
    RuntimeState& state,
    const StoragePaths& paths,
    std::string& reason) {

    // Never replace a valid primary with an older backup.
    RuntimeState primary_candidate = state;

    if (read_runtime_file(
            paths.primary,
            state,
            primary_candidate,
            reason)) {

        reason = "Recovery refused: primary storage is already valid.";
        return false;
    }

    // Validate the backup.
    RuntimeState backup_candidate = state;

    if (!read_runtime_file(
            paths.backup,
            state,
            backup_candidate,
            reason)) {

        reason = "Recovery failed: backup is invalid. " + reason;
        return false;
    }

    try {

        // Stage the backup.
        fs::copy_file(
            paths.backup,
            paths.temporary,
            fs::copy_options::overwrite_existing
        );

        // Validate the staged file.
        RuntimeState staged_candidate = state;

        if (!read_runtime_file(
                paths.temporary,
                state,
                staged_candidate,
                reason)) {

            reason = "Staged backup validation failed: " + reason;
            return false;
        }

        // Preserve the existing primary.
        if (fs::exists(paths.primary)) {

            const fs::path corrupt_path =
                paths.primary.string() + ".corrupt";

            fs::copy_file(
                paths.primary,
                corrupt_path,
                fs::copy_options::overwrite_existing
            );
        }

        // Install the staged backup.
        std::error_code error;

        fs::rename(
            paths.temporary,
            paths.primary,
            error
        );

        if (error) {
            reason = "Unable to install recovered primary: "
                     + error.message();
            return false;
        }

				// Load the restored primary.
				if (!load_runtime_state(state, paths, reason)) {
    				state.storage.storage_status = "FAILED";
    				return false;
				}
				
				// Mark the runtime as recovered.
				state.storage.recovery_performed = true;
				state.storage.storage_status = "RECOVERED";
				
				// Persist the recovery marker so it survives a restart.
				if (!save_runtime_state(state, paths, reason)) {
    				reason = "Recovery succeeded, but recovery metadata could not be saved: "
             				+ reason;
    				return false;
				}
				
				reason = "Primary successfully restored from backup.";
				
				return true;
    }
    catch (const std::exception& error) {

        reason = std::string("Backup recovery failed: ")
                 + error.what();

        return false;
    }
}

// ==================================================
// COMMAND HANDLERS
// ==================================================

void help_handler(
    RuntimeState &state,
    const CommandRegistry &registry,
    const std::string &arguments) {

  (void)state;
  (void)arguments;

  display_help(registry);
}

// --------------------------------------------------

void status_handler(
    RuntimeState &state,
    const CommandRegistry &registry,
    const std::string &arguments) {

  (void)registry;
  (void)arguments;

  std::cout << std::endl;
  std::cout << "KnowledgeOS Runtime Status" << std::endl;
  std::cout << "--------------------------" << std::endl;

  std::cout << "Name: "
            << state.name << std::endl;

  std::cout << "Version: "
            << state.version << std::endl;

  std::cout << "State: "
            << (state.running ? "ACTIVE" : "STOPPING")
            << std::endl;

  std::cout << "Commands processed: "
            << state.commands_processed << std::endl;

  std::cout << "Semantic revision: "
            << state.semantic_state.revision << std::endl;

  std::cout << "Active branch: "
            << state.active_branch << std::endl;

  std::cout << "Mutation records: "
            << state.mutation_history.size() << std::endl;

  std::cout << "Checkpoints: "
            << state.checkpoints.size() << std::endl;

	std::cout << "Persistence: ENABLED"
          	<< std::endl;
	
	std::cout << "Storage format: "
          	<< state.storage.format_version
          	<< std::endl;
	
	std::cout << "Storage status: "
          	<< state.storage.storage_status
          	<< std::endl;

	std::cout << "Storage generation: "
          	<< state.storage.generation
          	<< std::endl;
	
	std::cout << "Last successful save: "
          	<< state.storage.last_saved
          	<< std::endl;

	std::cout << "Recovery performed: "
          	<< (state.storage.recovery_performed ? "YES" : "NO")
          	<< std::endl;
          
  std::cout << std::endl;
}

// --------------------------------------------------

void state_handler(
    RuntimeState &state,
    const CommandRegistry &registry,
    const std::string &arguments) {

  (void)registry;
  (void)arguments;

  display_semantic_state(state);
}

// --------------------------------------------------

void set_handler(
    RuntimeState& state,
    const CommandRegistry& registry,
    const std::string& arguments) {

  (void)registry;

  std::istringstream stream(arguments);

  std::string property;

  stream >> property;

  std::string value;

  std::getline(stream, value);

  value = trim(value);

  if (property.empty()) {
    std::cout << "Usage: set description <value>"
              << std::endl;

    return;
  }

	apply_mutation(
    	state,
    	property,
    	value,
    	state.storage_paths
	);
}

// --------------------------------------------------

void history_handler(
    RuntimeState &state,
    const CommandRegistry &registry,
    const std::string &arguments) {

  (void)registry;
  (void)arguments;

  std::cout << std::endl;
  std::cout << "Semantic Mutation History"
            << std::endl;

  std::cout << "-------------------------"
            << std::endl;

  if (state.mutation_history.empty()) {
    std::cout << "No mutations recorded."
              << std::endl;

    return;
  }

  for (const auto &record : state.mutation_history) {

    std::cout << "Mutation ID: "
              << record.id << std::endl;
    
    std::cout << "Parent: "
              << record.parent_record_id << std::endl;
    
    std::cout << "Parent revision: "
              << record.parent_revision << std::endl;
          
    std::cout << "Revision: "
              << record.revision << std::endl;

    std::cout << "Branch: "
              << record.branch_id << std::endl;

    std::cout << "Property: "
              << record.property << std::endl;

    std::cout << "Previous: "
              << record.previous_value << std::endl;

    std::cout << "New: "
              << record.new_value << std::endl;

    std::cout << "-------------------------"
              << std::endl;
  }
}

// --------------------------------------------------

void branch_handler(
    RuntimeState &state,
    const CommandRegistry &registry,
    const std::string &arguments) {

  (void)registry;
  (void)arguments;

  std::cout << std::endl;
  std::cout << "Semantic Branch Status"
            << std::endl;

  std::cout << "----------------------"
            << std::endl;

  std::cout << "Active branch: "
            << state.active_branch << std::endl;

  std::cout << "Current revision: "
            << state.semantic_state.revision << std::endl;

  std::cout << "Branch management: "
            << "Single-branch mode" << std::endl;

  std::cout << std::endl;
}

// --------------------------------------------------

void checkpoint_handler(
    RuntimeState& state,
    const CommandRegistry& registry,
    const std::string& arguments) {

    (void)registry;
    (void)arguments;

    Checkpoint checkpoint;

    checkpoint.id =
        "checkpoint-" +
        std::to_string(state.checkpoints.size() + 1);

    checkpoint.branch_id = state.active_branch;

    checkpoint.revision =
        state.semantic_state.revision;

    checkpoint.snapshot =
        state.semantic_state;

    if (state.mutation_history.empty()) {
        checkpoint.mutation_record_id =
            state.lineage_anchor.id;
    }
    else {
        checkpoint.mutation_record_id =
            state.mutation_history.back().id;
    }

    // Prepare candidate runtime.

    RuntimeState candidate = state;

    candidate.checkpoints.push_back(checkpoint);

    std::string reason;

    // Validate before saving.

		if (!validate_lineage(candidate, reason)) {
		
    		std::cout << "Checkpoint rejected: "
              		<< reason << std::endl;
		
    		return;
		}
		
		if (!validate_all_checkpoints(candidate, reason)) {
		
    		std::cout << "Checkpoint rejected: "
              		<< reason << std::endl;
		
    		return;
		}

    // Persist before committing.

    if (!save_runtime_state(
            candidate,
            state.storage_paths,
            reason)) {

        std::cout << "Checkpoint rejected: "
                  << reason << std::endl;

        return;
    }

    state.checkpoints.swap(candidate.checkpoints);

		state.storage = candidate.storage;

    std::cout << "Checkpoint created."
              << std::endl;

    std::cout << "ID: "
              << checkpoint.id << std::endl;

    std::cout << "Revision: "
              << checkpoint.revision << std::endl;

    std::cout << "Mutation record: "
              << checkpoint.mutation_record_id << std::endl;
}

// --------------------------------------------------

void checkpoints_handler(
    RuntimeState &state,
    const CommandRegistry &registry,
    const std::string &arguments) {

  (void)registry;
  (void)arguments;

  std::cout << std::endl;
  std::cout << "Runtime Checkpoints"
            << std::endl;

  std::cout << "-------------------"
            << std::endl;

  if (state.checkpoints.empty()) {
    std::cout << "No checkpoints available."
              << std::endl;

    return;
  }

  for (const auto &checkpoint : state.checkpoints) {

    std::cout << "ID: "
              << checkpoint.id << std::endl;

    std::cout << "Branch: "
              << checkpoint.branch_id << std::endl;

    std::cout << "Revision: "
              << checkpoint.snapshot.revision << std::endl;

    std::cout << "Description: "
              << checkpoint.snapshot.description << std::endl;

    std::cout << "-------------------"
              << std::endl;
  }
}

// --------------------------------------------------

void lineage_handler(
    RuntimeState &state,
    const CommandRegistry &registry,
    const std::string &arguments) {

  (void)registry;
  (void)arguments;

  std::cout << std::endl;
  std::cout << "KnowledgeOS Continuity and Lineage"
            << std::endl;

  std::cout << "----------------------------------"
            << std::endl;

  std::cout << "Root anchor: "
            << state.lineage_anchor.id << std::endl;

  std::cout << "Root revision: "
            << state.lineage_anchor.snapshot.revision
            << std::endl;

  std::cout << "Mutation records: "
            << state.mutation_history.size() << std::endl;

  std::string reason;

  if (validate_lineage(state, reason)) {
    std::cout << "Lineage status: VERIFIED"
              << std::endl;
  }
  else {
    std::cout << "Lineage status: INVALID"
              << std::endl;
  }

  std::cout << "Result: "
            << reason << std::endl;

  std::cout << std::endl;
}

void reconstruct_handler(
    RuntimeState &state,
    const CommandRegistry &registry,
    const std::string &arguments) {

  (void)registry;
  (void)arguments;

  std::cout << std::endl;
  std::cout << "KnowledgeOS Semantic Reconstruction"
            << std::endl;

  std::cout << "-----------------------------------"
            << std::endl;

  std::cout << "Starting from root anchor: "
            << state.lineage_anchor.id
            << std::endl;

  std::cout << "Mutation records to replay: "
            << state.mutation_history.size()
            << std::endl;

  SemanticState reconstructed_state;

  std::string reason;

  // Execute reconstruction.

  if (!reconstruct_semantic_state(
          state,
          reconstructed_state,
          reason)) {

    std::cout << "Reconstruction status: FAILED"
              << std::endl;

    std::cout << "Reason: "
              << reason << std::endl;

    std::cout << std::endl;

    return;
  }

  // Display reconstructed state.

  std::cout << std::endl;
  std::cout << "Reconstructed Semantic State"
            << std::endl;

  std::cout << "----------------------------"
            << std::endl;

  std::cout << "Identity: "
            << reconstructed_state.identity
            << std::endl;

  std::cout << "Description: "
            << reconstructed_state.description
            << std::endl;

  std::cout << "Revision: "
            << reconstructed_state.revision
            << std::endl;

  // Compare against live runtime.

  const bool matches =
      reconstructed_state.identity ==
          state.semantic_state.identity &&
      reconstructed_state.description ==
          state.semantic_state.description &&
      reconstructed_state.revision ==
          state.semantic_state.revision;

  std::cout << std::endl;

  if (matches) {
    std::cout << "Reconstruction status: SUCCESS"
              << std::endl;

    std::cout << "Runtime comparison: MATCH"
              << std::endl;
  }
  else {
    std::cout << "Reconstruction status: SUCCESS"
              << std::endl;

    std::cout << "Runtime comparison: MISMATCH"
              << std::endl;
  }

  std::cout << "Result: "
            << reason << std::endl;

  std::cout << std::endl;
}

// --------------------------------------------------

void save_handler(
    RuntimeState& state,
    const CommandRegistry& registry,
    const std::string& arguments) {

    (void)registry;
    (void)arguments;

    std::string reason;

    if (save_runtime_state(
            state,
            state.storage_paths,
            reason)) {

        state.storage.storage_status = "SAVED";

        std::cout << "Runtime state saved."
                  << std::endl;
    }
    else {
        std::cout << "Save failed: "
                  << reason << std::endl;
    }
}

void storage_handler(
    RuntimeState& state,
    const CommandRegistry& registry,
    const std::string& arguments) {

    (void)registry;
    (void)arguments;

    std::cout << "\nPersistent Storage\n";
    std::cout << "------------------\n";

    std::cout << "Directory: "
              << state.storage_paths.directory.string()
              << std::endl;

    std::cout << "Primary: "
              << state.storage_paths.primary.string()
              << std::endl;

    std::cout << "Backup: "
              << state.storage_paths.backup.string()
              << std::endl;

    std::cout << "Temporary: "
              << state.storage_paths.temporary.string()
              << std::endl;

    std::cout << "Primary exists: "
              << (fs::exists(state.storage_paths.primary) ? "YES" : "NO")
              << std::endl;

    std::cout << "Backup exists: "
              << (fs::exists(state.storage_paths.backup) ? "YES" : "NO")
              << std::endl;

    std::cout << "Format version: "
              << state.storage.format_version
              << std::endl;

		std::cout << "Generation: "
          		<< state.storage.generation
          		<< std::endl;
		
		std::cout << "Last successful save: "
          		<< state.storage.last_saved
          		<< std::endl;
          
    std::cout << "Status: "
              << state.storage.storage_status
              << std::endl;
}

void storage_verify_handler(
    RuntimeState& state,
    const CommandRegistry& registry,
    const std::string& arguments) {

    (void)registry;
    (void)arguments;

    std::cout << "\nStorage Integrity Verification\n";
    std::cout << "------------------------------\n";

    std::string reason;

    // Validate primary independently.
    RuntimeState primary_candidate = state;

    const bool primary_valid =
        read_runtime_file(
            state.storage_paths.primary,
            state,
            primary_candidate,
            reason
        );

    std::cout << "Primary: "
              << (primary_valid ? "VALID" : "INVALID")
              << std::endl;

    if (!primary_valid) {
        std::cout << "Primary result: "
                  << reason << std::endl;
    }

    // Validate backup independently.
    bool backup_valid = false;
    bool backup_exists =
        fs::exists(state.storage_paths.backup);

    RuntimeState backup_candidate = state;

    if (backup_exists) {

        backup_valid =
            read_runtime_file(
                state.storage_paths.backup,
                state,
                backup_candidate,
                reason
            );

        std::cout << "Backup: "
                  << (backup_valid ? "VALID" : "INVALID")
                  << std::endl;

        if (!backup_valid) {
            std::cout << "Backup result: "
                      << reason << std::endl;
        }
    }
    else {
        std::cout << "Backup: NOT YET CREATED" << std::endl;
    }

    // Verify generation ordering.
    bool generation_order_valid = false;

    if (primary_valid && backup_valid) {

		const std::uint64_t primary_generation =
    		primary_candidate.storage.generation;
		
		const std::uint64_t backup_generation =
    		backup_candidate.storage.generation;
		
		if (backup_generation < primary_generation) {
		
    		generation_order_valid = true;
		}
		else if (backup_generation == primary_generation) {
		
    		generation_order_valid =
        		serialize_runtime(backup_candidate) ==
        		serialize_runtime(primary_candidate);
		}
		else {
		
    		generation_order_valid = false;
		}

        std::cout << "Generation ordering: "
                  << (generation_order_valid ? "VALID" : "INVALID")
                  << std::endl;

        std::cout << "Primary generation: "
                  << primary_candidate.storage.generation
                  << std::endl;

        std::cout << "Backup generation: "
                  << backup_candidate.storage.generation
                  << std::endl;
    }

    // Determine overall storage health.
    if (!primary_valid) {

        state.storage.storage_status = "FAILED";
    }
    else if (!backup_exists) {

        state.storage.storage_status = "DEGRADED";
    }
    else if (!backup_valid || !generation_order_valid) {

        state.storage.storage_status = "FAILED";
    }
    else {

        state.storage.storage_status = "HEALTHY";
    }

    std::cout << "\nOverall storage health: "
              << state.storage.storage_status
              << std::endl;

    if (state.storage.storage_status == "HEALTHY") {
        std::cout << "Primary and backup are independently valid."
                  << std::endl;
    }
    else if (state.storage.storage_status == "DEGRADED") {
        std::cout << "Primary is valid, but no backup is available yet."
                  << std::endl;
    }
    else {
        std::cout << "Storage integrity problems detected."
                  << std::endl;
    }
}

void storage_recover_handler(
    RuntimeState& state,
    const CommandRegistry& registry,
    const std::string& arguments) {

    (void)registry;

    if (trim(arguments) != "confirm") {

        std::cout << "Usage: storage-recover confirm"
                  << std::endl;

        return;
    }

    std::string reason;

    if (!recover_primary_from_backup(
            state,
            state.storage_paths,
            reason)) {

        std::cout << "Recovery failed: "
                  << reason << std::endl;

        return;
    }

    std::cout << "Backup recovery successful."
              << std::endl;

    std::cout << "Recovered generation: "
              << state.storage.generation
              << std::endl;

    std::cout << "Recovered revision: "
              << state.semantic_state.revision
              << std::endl;

    std::cout << "Recovered timestamp: "
              << state.storage.last_saved
              << std::endl;

    std::cout << "Run storage-verify to verify recovered storage."
              << std::endl;
}

void exit_handler(
    RuntimeState &state,
    const CommandRegistry &registry,
    const std::string &arguments) {

  (void)registry;
  (void)arguments;

  std::cout << "Shutting down KnowledgeOS..."
            << std::endl;

  state.running = false;
}

// ==================================================
// COMMAND REGISTRY INSPECTION
// ==================================================

void display_help(const CommandRegistry &registry) {

  std::cout << std::endl;
  std::cout << "Available commands:"
            << std::endl;

  for (const auto &entry : registry.entries) {

    std::cout << "  "
              << entry.first
              << " - "
              << entry.second.description
              << std::endl;
  }

  std::cout << std::endl;
}

// ==================================================
// COMMAND DISPATCH
// ==================================================

void dispatch_command(
    const std::string &input,
    RuntimeState &state,
    const CommandRegistry &registry) {

  std::istringstream stream(input);

  std::string command_name;

  stream >> command_name;

  if (command_name.empty()) {
    return;
  }

  std::string arguments;

  std::getline(stream, arguments);

  arguments = trim(arguments);

  state.commands_processed++;

  auto command = registry.entries.find(command_name);

  if (command == registry.entries.end()) {

    std::cout << "Unknown command: "
              << command_name << std::endl;

    return;
  }

  command->second.handler(
      state,
      registry,
      arguments
  );
}

// ==================================================
// INITIALIZATION
// ==================================================

bool initialize(
    RuntimeState& state) {

    std::cout << "Booting "
              << state.name
              << "..."
              << std::endl;

    std::cout << "Runtime version: "
              << state.version
              << std::endl;

    // Existing persistent state.

    if (fs::exists(state.storage_paths.primary)) {

        std::cout << "Persistent state detected."
                  << std::endl;

        std::string reason;

		if (!load_runtime_state(state, state.storage_paths, reason)) {
		
    		std::cerr << "\nPrimary storage could not be loaded."
              		<< std::endl;
		
    		std::cerr << "Reason: "
              		<< reason << std::endl;
		
    		std::cerr << "\nA backup recovery may be possible."
              		<< std::endl;
		
    		std::cerr << "Type RECOVER to restore the backup: "
              		<< std::flush;
		
    		std::string confirmation;
		
    		std::getline(std::cin, confirmation);
		
    		if (confirmation != "RECOVER") {
		
        		std::cerr << "Recovery cancelled."
                  		<< std::endl;
		
        		std::cerr << "Existing storage was not overwritten."
                  		<< std::endl;
		
        		return false;
    		}
		
    		if (!recover_primary_from_backup(
            		state,
            		state.storage_paths,
            		reason)) {
		
        		std::cerr << "Startup recovery failed: "
                  		<< reason << std::endl;
		
        		return false;
    		}
		
    		std::cout << "Backup recovery completed."
              		<< std::endl;
		
    		std::cout << "Recovered revision: "
              		<< state.semantic_state.revision
              		<< std::endl;
		}

        std::cout << "Persistent state restored."
                  << std::endl;

        std::cout << "Semantic revision restored: "
                  << state.semantic_state.revision
                  << std::endl;
    }

    // First execution.

    else {

        std::cout << "Initializing new KnowledgeOS environment."
                  << std::endl;

        state.lineage_anchor.id = "root";

        state.lineage_anchor.branch_id =
            state.active_branch;

        state.lineage_anchor.snapshot =
            state.semantic_state;

        std::string reason;

        if (!save_runtime_state(
        		state,
        		state.storage_paths,
        		reason)) {

            std::cerr << "Initial storage creation failed: "
                      << reason << std::endl;

            return false;
        }

        std::cout << "Initial persistent state created."
                  << std::endl;
    }

    std::string reason;

    if (!validate_lineage(state, reason)) {

        std::cerr << "Runtime validation failed: "
                  << reason << std::endl;

        return false;
    }

		if (!state.storage.recovery_performed) {
    		state.storage.storage_status = "PRIMARY_LOADED";
		}
		else {
    		state.storage.storage_status = "RECOVERED";
		}

    std::cout << "Active branch: "
              << state.active_branch
              << std::endl;

    return true;
}

// ==================================================
// MAIN
// ==================================================

int main() {

	RuntimeState runtime;
	
	CommandRegistry commands;
	
	if (!initialize(runtime)) {
    	return 1;
	}

  // Register commands.

  register_command(
      commands,
      "help",
      "Display available commands",
      help_handler
  );

  register_command(
      commands,
      "status",
      "Display runtime status",
      status_handler
  );

  register_command(
      commands,
      "state",
      "Display semantic state",
      state_handler
  );

  register_command(
      commands,
      "set",
      "Mutate semantic state",
      set_handler
  );

  register_command(
      commands,
      "history",
      "Display mutation history",
      history_handler
  );

  register_command(
      commands,
      "branch",
      "Display active branch",
      branch_handler
  );

  register_command(
      commands,
      "checkpoint",
      "Create a runtime checkpoint",
      checkpoint_handler
  );

  register_command(
      commands,
      "checkpoints",
      "Display runtime checkpoints",
      checkpoints_handler
  );

  register_command(
      commands,
      "lineage",
      "Validate semantic continuity and mutation lineage",
      lineage_handler
  );

  register_command(
      commands,
      "reconstruct",
      "Reconstruct semantic state from lineage",
      reconstruct_handler
  );

	register_command(
    	commands,
    	"checkpoint-inspect",
    	"Inspect checkpoint metadata",
    	checkpoint_inspect_handler
	);
	
	register_command(
    	commands,
    	"checkpoint-validate",
    	"Validate checkpoint against semantic lineage",
    	checkpoint_validate_handler
	);

	register_command(
    	commands,
    	"storage",
    	"Inspect persistent storage",
    	storage_handler
	);
	
	register_command(
    	commands,
    	"save",
    	"Save current runtime state",
    	save_handler
	);
	
	register_command(
    	commands,
    	"storage-verify",
    	"Verify persistent storage integrity",
    	storage_verify_handler
	);

	register_command(
    	commands,
    	"storage-recover",
    	"Recover primary storage from a validated backup",
    	storage_recover_handler
	);

  register_command(
      commands,
      "exit",
      "Shutdown KnowledgeOS",
      exit_handler
  );

  // Runtime execution loop.

  std::string input;

  while (runtime.running) {

    std::cout << "KOS:\\>" << std::flush;

    if (!std::getline(std::cin, input)) {

      std::cout << std::endl;

      break;
    }

    dispatch_command(input, runtime, commands);
  }

  return 0;
}
