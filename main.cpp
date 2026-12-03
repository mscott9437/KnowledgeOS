#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>
#include <exception>
#include <limits>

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

  SemanticState snapshot;
};

// ==================================================
// RUNTIME STATE
// ==================================================

struct RuntimeState {
  std::string name = "KnowledgeOS";
  std::string version = "0.5.0";

  bool running = true;

  unsigned int commands_processed = 0;

  std::string active_branch = "main";

  SemanticState semantic_state;

  LineageAnchor lineage_anchor;

  std::vector<MutationRecord> mutation_history;

  std::vector<Checkpoint> checkpoints;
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

void display_help(const CommandRegistry &registry);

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
    RuntimeState &state,
    const std::string &property,
    const std::string &new_value) {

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

  // Store lineage record before committing state.

  try {
    state.mutation_history.push_back(record);
  }
  catch (const std::exception &) {
    std::cout << "Mutation rejected: unable to record mutation."
              << std::endl;

    return false;
  }

  // Commit semantic state.

  state.semantic_state.description.swap(committed_value);

  state.semantic_state.revision = next_revision;

  std::cout << "Mutation accepted."
            << std::endl;

  std::cout << "Mutation ID: "
            << record.id << std::endl;

  std::cout << "Parent: "
            << record.parent_record_id << std::endl;

  std::cout << "Revision: "
            << state.semantic_state.revision
            << std::endl;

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
    RuntimeState &state,
    const CommandRegistry &registry,
    const std::string &arguments) {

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

  apply_mutation(state, property, value);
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
    RuntimeState &state,
    const CommandRegistry &registry,
    const std::string &arguments) {

  (void)registry;
  (void)arguments;

  Checkpoint checkpoint;

  checkpoint.id =
      "checkpoint-" +
      std::to_string(state.checkpoints.size() + 1);

  checkpoint.branch_id = state.active_branch;

  checkpoint.snapshot = state.semantic_state;

  state.checkpoints.push_back(checkpoint);

  std::cout << "Checkpoint created."
            << std::endl;

  std::cout << "ID: "
            << checkpoint.id << std::endl;

  std::cout << "Revision: "
            << checkpoint.snapshot.revision << std::endl;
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

void initialize(RuntimeState &state) {

  state.lineage_anchor.id = "root";
  
  state.lineage_anchor.branch_id =
      state.active_branch;
  
  state.lineage_anchor.snapshot =
      state.semantic_state;

  std::cout << "Booting "
            << state.name
            << "..."
            << std::endl;

  std::cout << "Runtime version: "
            << state.version
            << std::endl;

  std::cout << "Active branch: "
            << state.active_branch
            << std::endl;
}

// ==================================================
// MAIN
// ==================================================

int main() {

  RuntimeState runtime;

  CommandRegistry commands;

  initialize(runtime);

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
